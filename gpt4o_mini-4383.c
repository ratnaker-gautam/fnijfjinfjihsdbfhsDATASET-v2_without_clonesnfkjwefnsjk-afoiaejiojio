//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

// Constants
#define PING_PKT_SIZE 64
#define PING_SLEEP_RATE 1000000 // microseconds
#define PACKET_COUNT 4

// ICMP Packet structure
struct ping_pkt {
    struct icmphdr hdr;
    char msg[PING_PKT_SIZE - sizeof(struct icmphdr)];
};

// Global variables
int ping_count = 0, ping_received = 0;

// Function to calculate checksum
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

// Function to send ping requests
void send_ping(int sockfd, struct sockaddr_in *addr) {
    struct ping_pkt pkt;
    pkt.hdr.type = ICMP_ECHO;
    pkt.hdr.un.echo.id = getpid();
    pkt.hdr.un.echo.sequence = ping_count++;
    pkt.hdr.checksum = checksum(&pkt, sizeof(pkt));

    // Sending packet
    int sent = sendto(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *)addr, sizeof(*addr));
    
    if (sent <= 0) {
        perror("Failed to send packet");
    } else {
        printf("Sent packet %d, %d bytes\n", ping_count, sent);
    }
}

// Function to receive ping responses
void receive_ping(int sockfd) {
    struct sockaddr_in r_addr;
    socklen_t len = sizeof(r_addr);
    char buffer[1024];

    int bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&r_addr, &len);
    if (bytes_received > 0) {
        struct iphdr *ip_hdr = (struct iphdr *)buffer;
        struct icmphdr *icmp_hdr = (struct icmphdr *)(buffer + (ip_hdr->ihl * 4));

        if (icmp_hdr->type == ICMP_ECHOREPLY && icmp_hdr->un.echo.id == getpid()) {
            ping_received++;
            printf("Received reply from %s: seq=%d\n", inet_ntoa(r_addr.sin_addr), icmp_hdr->un.echo.sequence);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip_address = argv[1];
    int sockfd;
    struct sockaddr_in addr;

    // Creating a raw socket
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_address);

    // Starting the ping test
    printf("Pinging %s with %d bytes of data:\n", ip_address, sizeof(struct ping_pkt));
    
    for (ping_count = 0; ping_count < PACKET_COUNT; ping_count++) {
        send_ping(sockfd, &addr);
        receive_ping(sockfd);
        usleep(PING_SLEEP_RATE);
    }

    // Closing the socket and printing results
    close(sockfd);
    printf("\n--- %s ping statistics ---\n", ip_address);
    printf("%d packets transmitted, %d received, %.2f%% packet loss\n",
           PACKET_COUNT, ping_received, ((PACKET_COUNT - ping_received) / (float)PACKET_COUNT) * 100);

    return 0;
}