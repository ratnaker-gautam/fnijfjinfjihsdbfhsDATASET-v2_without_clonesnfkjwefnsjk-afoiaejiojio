//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <linux/if_ether.h>
#include <linux/if_packet.h>

#define BUFFER_SIZE 65536

void process_packet(unsigned char* buffer, int size) {
    struct iphdr *ip_header = (struct iphdr *)(buffer + sizeof(struct ethhdr));
    struct sockaddr_in source, dest;

    memset(&source, 0, sizeof(source));
    memset(&dest, 0, sizeof(dest));

    source.sin_addr.s_addr = ip_header->saddr;
    dest.sin_addr.s_addr = ip_header->daddr;

    printf("Packet captured:\n");
    printf("Source IP: %s\n", inet_ntoa(source.sin_addr));
    printf("Destination IP: %s\n", inet_ntoa(dest.sin_addr));
    printf("Protocol: %d\n", ip_header->protocol);
    printf("IP Header Length: %d bytes\n\n", ip_header->ihl * 4);
}

int main() {
    int sockfd;
    struct sockaddr saddr;
    uint socklen = sizeof(saddr);
    unsigned char *buffer = (unsigned char *)malloc(BUFFER_SIZE);

    if (buffer == NULL) {
        perror("Unable to allocate memory");
        return 1;
    }

    // Create a raw socket that shall capture all packets
    sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd < 0) {
        perror("Socket creation failed");
        free(buffer);
        return 1;
    }

    printf("Starting network packet monitoring...\n");

    while (1) {
        // Receive packets and process them
        int bytes_received = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, &saddr, &socklen);
        if (bytes_received < 0) {
            perror("Failed to receive packets");
            free(buffer);
            close(sockfd);
            return 1;
        }
        
        process_packet(buffer, bytes_received);
    }

    // Clean up resources (this won't actually be reached in a while loop)
    free(buffer);
    close(sockfd);
    return 0;
}