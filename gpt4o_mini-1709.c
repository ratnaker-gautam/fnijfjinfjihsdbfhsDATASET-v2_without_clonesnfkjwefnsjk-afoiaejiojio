//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/ip_icmp.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>
#include <time.h>
#include <netdb.h>

#define PACKET_SIZE 64
#define TIMEOUT 2
#define MAX_ATTEMPTS 3

struct ping_stats {
    int sent;
    int received;
    int min_time;
    int max_time;
    float avg_time;
};

void calculate_times(struct ping_stats *stats, int time) {
    if (stats->min_time == 0 || time < stats->min_time) {
        stats->min_time = time;
    }
    if (stats->max_time < time) {
        stats->max_time = time;
    }
    stats->avg_time = (stats->avg_time * (stats->received - 1) + time) / stats->received;
}

unsigned short checksum(void *b, int len) {    
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2) 
        sum += *buf++;
    
    if (len == 1) 
        sum += *(unsigned char *)buf;

    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

void ping(const char *address, struct ping_stats *stats) {
    int sockfd;
    struct sockaddr_in addr;
    struct icmphdr icmp_hdr;
    char packet[PACKET_SIZE];
    struct timeval start_time, end_time;
    
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(address);

    memset(packet, 0, PACKET_SIZE);
    memset(&icmp_hdr, 0, sizeof(icmp_hdr));
    icmp_hdr.type = ICMP_ECHO;
    icmp_hdr.un.echo.id = getpid();
    icmp_hdr.un.echo.sequence = stats->sent + 1;
    icmp_hdr.checksum = checksum(&icmp_hdr, sizeof(icmp_hdr));

    gettimeofday(&start_time, NULL);
    if (sendto(sockfd, &icmp_hdr, sizeof(icmp_hdr), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0) {
        perror("Send failed");
    } else {
        stats->sent++;
        char buffer[PACKET_SIZE];
        socklen_t addr_len = sizeof(addr);
        fd_set readfds;
        
        while (1) {
            FD_ZERO(&readfds);
            FD_SET(sockfd, &readfds);
            struct timeval tv = {TIMEOUT, 0};
            int res = select(sockfd + 1, &readfds, NULL, NULL, &tv);
            if (res < 0) {
                perror("Select failed");
                break;
            } else if (res == 0) {
                printf("Request timed out.\n");
                return;
            } else {
                int bytes = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr, &addr_len);
                if (bytes < 0) {
                    perror("Receive failed");
                    return;
                }

                struct iphdr *ip_hdr = (struct iphdr *)buffer;
                icmp_hdr = *(struct icmphdr *)(buffer + (ip_hdr->ihl * 4));

                if (icmp_hdr.type == ICMP_ECHOREPLY && icmp_hdr.un.echo.id == getpid()) {
                    gettimeofday(&end_time, NULL);
                    int rtt = (end_time.tv_sec - start_time.tv_sec) * 1000 + (end_time.tv_usec - start_time.tv_usec) / 1000;
                    printf("Reply from %s: bytes=%d time=%d ms\n", address, bytes, rtt);
                    stats->received++;
                    calculate_times(stats, rtt);
                    break;
                }
            }
        }
    }
    close(sockfd);
}

void print_stats(struct ping_stats *stats) {
    printf("\n--- Ping statistics for %d packets ---\n", stats->sent);
    printf("%d packets transmitted, %d received, %.1f%% packet loss\n",
           stats->sent, stats->received, 
           (stats->sent - stats->received) * 100.0 / stats->sent);
    if (stats->received > 0) {
        printf("RTT min/avg/max = %d/%d/%d ms\n", stats->min_time, (int)stats->avg_time, stats->max_time);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct ping_stats stats = {0, 0, 0, 0, 0.0};

    for (int i = 0; i < MAX_ATTEMPTS; i++) {
        ping(argv[1], &stats);
        sleep(1);
    }
    
    print_stats(&stats);

    return EXIT_SUCCESS;
}