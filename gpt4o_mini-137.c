//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <unistd.h>

#define BUFFER_SIZE 65536

// Function to check if an IP address is in the allowed list
int is_allowed(const char *ip) {
    const char *allowed_ips[] = {
        "192.168.1.1",  // Example: Allow a specific IP
        "10.0.0.5",     // Example: Allow another specific IP
        NULL
    };
    
    for (int i = 0; allowed_ips[i] != NULL; i++) {
        if (strcmp(ip, allowed_ips[i]) == 0) {
            return 1; // IP is allowed
        }
    }
    
    return 0; // IP is not allowed
}

// Function to process incoming packets
void process_packet(unsigned char *buffer, int size) {
    struct iphdr *ip_header = (struct iphdr *)buffer;

    // Convert IP address from network byte order to string
    struct in_addr ip_addr;
    ip_addr.s_addr = ip_header->saddr;

    char ip_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ip_addr, ip_str, sizeof(ip_str));

    // Check if the IP is allowed
    if (is_allowed(ip_str)) {
        printf("Allowed packet from %s\n", ip_str);
    } else {
        printf("Dropped packet from %s\n", ip_str);
        return; // Drop the packet
    }

    // Process packet (here, we're just printing its size)
    printf("Processed packet size: %d bytes\n", size);
}

int main() {
    unsigned char *buffer = (unsigned char *)malloc(BUFFER_SIZE);
    if (buffer == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Create a raw socket for IPv4
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        free(buffer);
        exit(EXIT_FAILURE);
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(sockfd, IPPROTO_IP, IP_HDRINCL, &opt, sizeof(opt)) < 0) {
        perror("Set socket options failed");
        close(sockfd);
        free(buffer);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;

    // Start sniffing packets
    while (1) {
        socklen_t addr_len = sizeof(addr);
        int packet_size = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&addr, &addr_len);
        if (packet_size < 0) {
            perror("Packet receive failed");
            break; // Exit if there's an error
        }

        // Process the received packet
        process_packet(buffer, packet_size);
    }

    // Clean up resources
    close(sockfd);
    free(buffer);
    return 0;
}