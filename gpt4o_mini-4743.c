//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <errno.h>
#include <time.h>

#define PING_PKT_SIZE 64
#define PING_INTERVAL 1 // in seconds

struct ping_packet {
    struct icmphdr hdr;
    char msg[PING_PKT_SIZE - sizeof(struct icmphdr)];
};

// Function Declarations
int create_socket();
void send_ping(int sockfd, const char *ip_addr);
void receive_ping(int sockfd);
unsigned short checksum(void *b, int len);
void ping(const char *ip_addr);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    ping(argv[1]);
    return 0;
}

// Function to create raw socket
int create_socket() {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Function to send ping request
void send_ping(int sockfd, const char *ip_addr) {
    struct sockaddr_in addr;
    struct ping_packet pkt;
    addr.sin_family = AF_INET;
    addr.sin_port = 0;
    addr.sin_addr.s_addr = inet_addr(ip_addr);

    // Fill packet data
    pkt.hdr.type = ICMP_ECHO;
    pkt.hdr.un.echo.id = getpid();
    pkt.hdr.un.echo.sequence = 1;
    pkt.hdr.checksum = 0;
    memset(pkt.msg, 'E', sizeof(pkt.msg));
    
    pkt.hdr.checksum = checksum(&pkt, sizeof(pkt));

    // Sending packet
    if (sendto(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Ping request failed");
    }
}

// Function to receive ping response
void receive_ping(int sockfd) {
    char buffer[1024];
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    
    int bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&addr, &addr_len);
    if (bytes_received < 0) {
        perror("Failed to receive ping response");
        return;
    }

    struct iphdr *ip_header = (struct iphdr*) buffer;
    struct icmphdr *icmp_header = (struct icmphdr*) (buffer + (ip_header->ihl * 4));
    
    if (icmp_header->type == ICMP_ECHOREPLY) {
        printf("Received reply from %s: seq=%d\n", inet_ntoa(addr.sin_addr), icmp_header->un.echo.sequence);
    } else {
        printf("Received non-echo reply\n");
    }
}

// Function to calculate checksum
unsigned short checksum(void *b, int len) {
    unsigned short *buf = b;
    unsigned int sum = 0;
    
    for (int i = 0; i < len / 2; i++) {
        sum += *buf++;
    }
    
    if (len % 2) {
        sum += *((unsigned char*)buf);
    }
    
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    return (unsigned short)(~sum);
}

// Main Function to perform ping
void ping(const char *ip_addr) {
    int sockfd = create_socket();
    
    while (1) {
        send_ping(sockfd, ip_addr);
        receive_ping(sockfd);
        sleep(PING_INTERVAL);
    }

    close(sockfd);
}