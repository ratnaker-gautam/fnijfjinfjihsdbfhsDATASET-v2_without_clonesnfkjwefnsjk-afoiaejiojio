//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <errno.h>
#include <time.h>

#define PACKET_SIZE 64
#define PING_COUNT 4

struct ping_packet {
    struct icmphdr hdr;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
};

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

void ping(const char *ip_addr) {
    struct sockaddr_in addr; 
    struct ping_packet packet;
    struct sockaddr_in r_addr;
    struct timeval start_time, end_time;
    socklen_t addr_len = sizeof(r_addr);
    int sockfd, i, n;
    
    addr.sin_family = AF_INET;
    addr.sin_port = htons(0);
    addr.sin_addr.s_addr = inet_addr(ip_addr);

    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < PING_COUNT; i++) {
        memset(&packet, 0, sizeof(packet));
        
        packet.hdr.type = ICMP_ECHO;
        packet.hdr.un.echo.id = getpid();
        packet.hdr.un.echo.sequence = i + 1;
        packet.hdr.checksum = checksum(&packet, sizeof(packet));

        gettimeofday(&start_time, NULL);

        if (sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0) {
            perror("Send failed");
            continue;
        }

        n = recvfrom(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&r_addr, &addr_len);
        gettimeofday(&end_time, NULL);

        if (n < 0) {
            perror("Receive failed");
        } else {
            if (packet.hdr.type == ICMP_ECHOREPLY) {
                double rtt = (end_time.tv_sec - start_time.tv_sec) * 1000.0; 
                rtt += (end_time.tv_usec - start_time.tv_usec) / 1000.0; 
                printf("Reply from %s: bytes=%d time=%.2f ms\n", ip_addr, n, rtt);
            }
        }
        sleep(1); // Delay before the next ping
    }
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *ip_addr = argv[1];
    printf("Pinging %s with %d bytes of data:\n", ip_addr, PACKET_SIZE);
    ping(ip_addr);

    return EXIT_SUCCESS;
}