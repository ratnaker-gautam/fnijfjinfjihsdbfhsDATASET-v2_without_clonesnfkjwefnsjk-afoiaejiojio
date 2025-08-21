//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

#define PING_PKT_S 64
#define PING_SLEEP_RATE 1000000 // 1 second sleep rate
#define PING_COUNT 4

// ICMP Header
struct icmp_packet {
    struct icmp_header {
        unsigned char type; // ICMP message type
        unsigned char code; // ICMP code
        unsigned short checksum; // Checksum
        unsigned short id; // Packet ID
        unsigned short sequence; // Sequence number
    } hdr;
    char msg[PING_PKT_S - sizeof(struct icmp_header)]; // Message
};

// Function to calculate the checksum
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

// Function to create a raw socket
int create_raw_socket() {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket Creation Failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to set the socket options
void set_socket_options(int sockfd) {
    int opt = 1;
    if (setsockopt(sockfd, IPPROTO_IP, IP_HDRINCL, &opt, sizeof(opt)) < 0) {
        perror("Set Socket Options Failed");
        exit(EXIT_FAILURE);
    }
}

// Function to send a ping
void send_ping(int sockfd, struct sockaddr_in *addr, int ping_count) {
    struct icmp_packet packet;
    int i;
    packet.hdr.type = ICMP_ECHO;
    packet.hdr.code = 0;
    packet.hdr.id = htons(getpid());
    
    for (i = 0; i < ping_count; i++) {
        packet.hdr.sequence = htons(i);
        strcpy(packet.msg, "PING");
        packet.hdr.checksum = checksum(&packet, sizeof(packet));

        if (sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)addr, sizeof(*addr)) <= 0) {
            perror("Ping Send Failed");
            break;
        }
        
        printf("Sent Ping to %s: %d bytes\n", inet_ntoa(addr->sin_addr), sizeof(packet));
        usleep(PING_SLEEP_RATE);
    }
}

// Function to receive a pong
void receive_pong(int sockfd) {
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    char buffer[1024];
    int bytes_received;
    
    while (1) {
        bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr, &addr_len);
        if (bytes_received < 0) {
            perror("Receive Failed");
            exit(EXIT_FAILURE);
        }
        // Process received data
        struct icmp_header *icmp_hdr = (struct icmp_header *)(buffer + (sizeof(struct iphdr)));
        if (icmp_hdr->type == ICMP_ECHOREPLY) {
            printf("Received Pong from %s: %d bytes\n", inet_ntoa(addr.sin_addr), bytes_received);
            break;
        }
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    
    // Convert IP address from string to binary form
    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid IP Address\n");
        exit(EXIT_FAILURE);
    }
    
    int sockfd = create_raw_socket();
    set_socket_options(sockfd);
    
    printf("Starting Ping Test to %s...\n", argv[1]);
    
    send_ping(sockfd, &addr, PING_COUNT);
    receive_pong(sockfd);
    
    close(sockfd);
    printf("Ping Test Completed!\n");
    return 0;
}