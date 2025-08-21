//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

#define BUF_SIZE 65536
#define PORT 8080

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

// Function to monitor QoS parameters
void monitor_qos(int sockfd) {
    char buffer[BUF_SIZE];
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);
    int bytes_received;

    while (1) {
        bytes_received = recvfrom(sockfd, buffer, BUF_SIZE, 0,
                                  (struct sockaddr*)&address, &addr_len);
        if (bytes_received < 0) {
            perror("Error receiving data");
            continue;
        }

        struct iphdr *ip_header = (struct iphdr *)buffer;
        struct udphdr *udp_header = (struct udphdr *)(buffer + ip_header->ihl * 4);

        printf("Received packet from %s:%d\n", inet_ntoa(address.sin_addr), ntohs(udp_header->source));
        printf("IP Protocol: %d\n", ip_header->protocol);
        printf("UDP Length: %d\n", ntohs(udp_header->len));
        printf("Checksum: 0x%04x\n", ntohs(udp_header->check));

        // Check UDP header checksum
        if (checksum(udp_header, ntohs(udp_header->len)) == 0) {
            printf("Packet is valid\n\n");
        } else {
            printf("Packet has errors\n\n");
        }

        usleep(500000); // Sleep for 500 milliseconds
    }
}

// Function to create a raw socket
int create_socket() {
    int sockfd;

    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_UDP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// Main function
int main() {
    int sockfd;
    struct sockaddr_in addr;

    sockfd = create_socket();

    // Bind socket to receive packets
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("QoS Monitor is running...\n");
    monitor_qos(sockfd);

    close(sockfd);
    return 0;
}