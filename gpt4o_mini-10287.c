//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>
#include <time.h>

#define PACKET_SIZE 64
#define TIMEOUT 1
#define PING_COUNT 5

struct ping_packet {
    struct icmphdr hdr;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
};

volatile int ping_received = 0;

void handle_signal(int signal) {
    ping_received = 1;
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

void send_ping(int sockfd, struct sockaddr_in *addr, int seq) {
    struct ping_packet packet;
    packet.hdr.type = ICMP_ECHO;
    packet.hdr.un.echo.id = getpid();
    packet.hdr.un.echo.sequence = seq;
    packet.hdr.checksum = checksum(&packet, sizeof(packet));

    sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)addr, sizeof(*addr));
}

void receive_ping(int sockfd) {
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    char buffer[PACKET_SIZE];
    struct iphdr *ip_header;
    struct icmphdr *icmp_header;
    ssize_t bytes_received;

    if ((bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr, &addr_len)) < 0) {
        perror("Recvfrom failed");
        return;
    }

    ip_header = (struct iphdr *)buffer;
    icmp_header = (struct icmphdr *)(buffer + (ip_header->ihl * 4));
    
    if (icmp_header->type == ICMP_ECHOREPLY) {
        int rtt = clock() - *(int *)(icmp_header + 1);
        printf("Received pong from %s: seq=%d time=%d ms\n", inet_ntoa(addr.sin_addr), icmp_header->un.echo.sequence, rtt);
        ping_received = 1;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    int sockfd;
    struct sockaddr_in addr;
    struct timespec start, end;

    // Setting up the signal handler for Ctrl+C
    signal(SIGINT, handle_signal);

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Socket error");
        return 1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address: %s\n", argv[1]);
        return 1;
    }

    printf("Pinging %s:\n", argv[1]);

    for (int seq = 1; seq <= PING_COUNT; seq++) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        send_ping(sockfd, &addr, seq);
        
        ping_received = 0;

        while (!ping_received) {
            receive_ping(sockfd);
            usleep(100000); // Sleep for 100ms
            if (ping_received) break;
        }

        clock_gettime(CLOCK_MONOTONIC, &end);
        double time_taken = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1000000.0;

        if (!ping_received) {
            printf("Request timed out for seq=%d\n", seq);
        }

        sleep(TIMEOUT); // Wait before sending next ping
    }

    close(sockfd);
    printf("Ping test completed.\n");
    return 0;
}