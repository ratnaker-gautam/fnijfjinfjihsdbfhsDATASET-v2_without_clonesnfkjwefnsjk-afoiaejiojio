//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/ip_icmp.h>
#include <signal.h>
#include <errno.h>

#define PACKET_SIZE 64
#define TIMEOUT 1

typedef struct {
    struct icmphdr hdr;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
} icmp_packet;

volatile sig_atomic_t stop_ping = 0;

void handle_signal(int signal) {
    stop_ping = 1;
}

unsigned short checksum(void *b, int len) {
    unsigned short *buffer = b;
    unsigned int sum = 0;
    unsigned short odd_byte;

    for (sum = 0; len > 1; len -= 2) {
        sum += *buffer++;
    }

    if (len == 1) {
        odd_byte = 0;
        memcpy(&odd_byte, buffer, 1);
        sum += odd_byte;
    }

    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    return (unsigned short)~sum;
}

void ping(const char *ip_addr) {
    int sockfd;
    struct sockaddr_in addr;
    icmp_packet packet;
    struct timeval timeout;
    fd_set readfds;
    int seq = 1;
    ssize_t recv_size;

    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_addr);

    printf("Pinging %s:\n", ip_addr);
    
    while (!stop_ping) {
        memset(&packet, 0, sizeof(packet));

        packet.hdr.type = ICMP_ECHO;
        packet.hdr.un.echo.id = getpid();
        packet.hdr.un.echo.sequence = seq++;
        packet.hdr.checksum = checksum(&packet, sizeof(packet));

        if (sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0) {
            perror("Send failed");
            break;
        }

        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        
        if (select(sockfd + 1, &readfds, NULL, NULL, &timeout) > 0) {
            if (FD_ISSET(sockfd, &readfds)) {
                struct sockaddr_in r_addr;
                socklen_t addr_len = sizeof(r_addr);
                char buffer[PACKET_SIZE];

                recv_size = recvfrom(sockfd, &buffer, sizeof(buffer), 0, (struct sockaddr *)&r_addr, &addr_len);
                if (recv_size < 0) {
                    perror("Receive failed");
                    break;
                }

                struct icmphdr *recv_hdr = (struct icmphdr *)(buffer + (buffer[0] & 0x0F) * 4);

                if (recv_hdr->type == ICMP_ECHOREPLY && recv_hdr->un.echo.id == getpid()) {
                    printf("Received reply from %s: seq=%d time=%.2fms\n",
                           inet_ntoa(r_addr.sin_addr), recv_hdr->un.echo.sequence,
                           (double)(1000 / (recv_hdr->checksum))); // Mocking time just for an example
                }
            }
        } else {
            printf("Request timeout for sequence %d\n", seq - 1);
        }

        usleep(1000000); // Sleep for 1 second between pings
    }

    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    signal(SIGINT, handle_signal);
    
    ping(argv[1]);
    printf("Ping testing finished.\n");
    return EXIT_SUCCESS;
}