//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 8080 // Port to listen on
#define BUFF_SIZE 2048 // Buffer size for incoming packets

void log_packet(struct iphdr *ip_header, struct tcphdr *tcp_header);
void block_connection(const char *ip);
int check_rules(const char *ip);
void handle_packet(char *buffer, ssize_t size);

int main() {
    int sockfd;
    struct sockaddr_in addr;
    char buffer[BUFF_SIZE];

    // Create a raw socket that captures TCP packets
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Configure the address structure
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("0.0.0.0");
    
    // Binding to interface
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        return 1;
    }

    printf("Firewall is running... Listening for incoming packets on port %d\n", PORT);

    while (1) {
        ssize_t packet_size;
        packet_size = recv(sockfd, buffer, BUFF_SIZE, 0);
        if (packet_size < 0) {
            perror("Receive failed");
            continue;
        }

        handle_packet(buffer, packet_size);
    }

    close(sockfd);
    return 0;
}

// Function to log packet information
void log_packet(struct iphdr *ip_header, struct tcphdr *tcp_header) {
    printf("Packet received: \n");
    printf("Source IP: %d.%d.%d.%d\n",
           (ip_header->saddr & 0xff),
           (ip_header->saddr >> 8 & 0xff),
           (ip_header->saddr >> 16 & 0xff),
           (ip_header->saddr >> 24 & 0xff));
    printf("Destination Port: %d\n", ntohs(tcp_header->dest));
}

// Function to simulate blocking a connection
void block_connection(const char *ip) {
    printf("Blocking connection from IP: %s\n", ip);
}

// Function to check if the IP is allowed
int check_rules(const char *ip) {
    // Example rule: Block 192.168.1.100
    if (strcmp(ip, "192.168.1.100") == 0) {
        return 0; // Block
    }
    return 1; // Allow
}

// Function to handle incoming packets
void handle_packet(char *buffer, ssize_t size) {
    struct iphdr *ip_header = (struct iphdr *)buffer;
    struct tcphdr *tcp_header = (struct tcphdr *)(buffer + ip_header->ihl * 4);
    
    // Check incoming IP address
    char source_ip[16];
    sprintf(source_ip, "%d.%d.%d.%d",
            (ip_header->saddr & 0xff),
            (ip_header->saddr >> 8 & 0xff),
            (ip_header->saddr >> 16 & 0xff),
            (ip_header->saddr >> 24 & 0xff));

    if (check_rules(source_ip) == 0) {
        block_connection(source_ip);
        return; // Block the connection
    }

    log_packet(ip_header, tcp_header);
}