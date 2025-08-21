//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip_icmp.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <arpa/inet.h>

#define BUF_SIZE 2048

// Function prototypes
void initialize_socket(int *sockfd);
void scan_network(int sockfd);
void parse_packet(unsigned char *buffer, int size);
void print_mac_address(unsigned char *mac);

int main() {
    int sockfd;
    
    printf("Starting Wireless Network Scanner...\n");
    
    // Initialize socket for packet capturing
    initialize_socket(&sockfd);
    
    // Begin scanning the network
    scan_network(sockfd);
    
    close(sockfd);
    return 0;
}

void initialize_socket(int *sockfd) {
    *sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (*sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options to capture all packets
    int opt = 1;
    if (setsockopt(*sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Setting socket options failed");
        close(*sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Socket initialized successfully.\n");
}

void scan_network(int sockfd) {
    unsigned char buffer[BUF_SIZE];
    int data_size;

    printf("Listening for packets...\n");

    while (1) {
        // Receive packets
        data_size = recv(sockfd, buffer, BUF_SIZE, 0);
        if (data_size < 0) {
            perror("Receive failed");
            break;
        }

        // Parse the received packet
        parse_packet(buffer, data_size);
    }
}

void parse_packet(unsigned char *buffer, int size) {
    struct ethhdr *eth = (struct ethhdr *)buffer;

    // Check for an Ethernet frame
    if (ntohs(eth->h_proto) == ETH_P_IP) {
        unsigned char *ip = buffer + sizeof(struct ethhdr);
        struct iphdr *iph = (struct iphdr *)ip;
        
        // Print source MAC and IP addresses
        printf("Source MAC Address: ");
        print_mac_address(eth->h_source);
        printf("Source IP Address: %s\n", inet_ntoa(*(struct in_addr *)&iph->saddr));
    }
}

void print_mac_address(unsigned char *mac) {
    for (int i = 0; i < 5; i++) {
        printf("%02X:", mac[i]);
    }
    printf("%02X\n", mac[5]);
}