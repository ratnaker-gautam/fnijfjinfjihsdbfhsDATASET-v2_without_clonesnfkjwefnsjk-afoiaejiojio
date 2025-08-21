//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <netinet/in.h>
#include <errno.h>
#include <signal.h>
#include <time.h>

#define PACKET_SIZE 64
#define TIMEOUT 1
#define MAX_WAIT_TIME 1

struct ping_packet {
    struct icmphdr hdr;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
};

volatile sig_atomic_t got_alarm = 0;

void sigalrm_handler(int signo) {
    got_alarm = 1;
}

unsigned short checksum(void *b, int len) {
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2) {
        sum += *buf++;
    }
    if (len == 1) {
        sum += *(unsigned char *)buf;
    }
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

int ping(const char *ip_addr) {
    int sockfd;
    struct sockaddr_in addr;
    struct ping_packet pkt;
    struct timespec start, stop;
    struct timeval timeout;
    int seq = 1;
    ssize_t bytes;

    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket Error");
        return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_addr);

    memset(&pkt, 0, sizeof(pkt));
    pkt.hdr.type = ICMP_ECHO;
    pkt.hdr.un.echo.sequence = seq;
    pkt.hdr.un.echo.id = getpid();
    pkt.hdr.checksum = checksum(&pkt, sizeof(pkt));

    clock_gettime(CLOCK_MONOTONIC, &start);
    signal(SIGALRM, sigalrm_handler);
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    printf("Pinging %s:\n", ip_addr);

    while (1) {
        got_alarm = 0;
        alarm(MAX_WAIT_TIME);
        bytes = sendto(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *)&addr, sizeof(addr));

        if (bytes < 0) {
            perror("Send Error");
            break;
        }

        char buffer[PACKET_SIZE];
        socklen_t addr_len = sizeof(addr);
        bytes = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr, &addr_len);

        if (bytes < 0) {
            if (got_alarm) {
                printf("Request timed out.\n");
            } else {
                perror("Recv Error");
            }
        } else {
            clock_gettime(CLOCK_MONOTONIC, &stop);
            double elapsed = (stop.tv_sec - start.tv_sec) * 1000.0 + (stop.tv_nsec - start.tv_nsec) / 1000000.0;
            struct icmphdr *recv_hdr = (struct icmphdr *)(buffer + (buffer[0] & 0x0F) * 4);
            if (recv_hdr->type == ICMP_ECHOREPLY && recv_hdr->un.echo.id == pkt.hdr.un.echo.id) {
                printf("Reply from %s: bytes=%zd time=%.2f ms seq=%d\n", ip_addr, bytes, elapsed, seq);
                break;
            }
        }
        seq++;
    }

    close(sockfd);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP_ADDRESS>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *target_ip = argv[1];
    if (ping(target_ip) != 0) {
        fprintf(stderr, "Ping failed!\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}