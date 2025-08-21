//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: modular
#include <stdio.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

int main() {
    int sockfd, bytes_read;
    struct sockaddr_in server_addr;
    struct iphdr *ip_header;
    struct tcphdr *tcp_header;
    char buffer[BUFFER_SIZE];
    char ip_address[INET_ADDRSTRLEN];
    char tcp_port[6];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP)) < 0) {
        perror("socket creation failed");
        return -1;
    }

    // Fill server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("192.168.0.1");
    server_addr.sin_port = htons(80);

    // Bind socket to an address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return -1;
    }

    // Listen on the socket
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        return -1;
    }

    while (1) {
        // Receive a packet
        if ((bytes_read = recv(sockfd, buffer, BUFFER_SIZE, 0)) < 0) {
            perror("recv failed");
            continue;
        }

        // Get IP header
        ip_header = (struct iphdr *)buffer;
        if (ip_header->protocol!= IPPROTO_TCP) {
            continue;
        }

        // Get TCP header
        tcp_header = (struct tcphdr *)((char *)ip_header + sizeof(struct iphdr));

        // Print IP address and port
        inet_ntop(AF_INET, &(ip_header->saddr), ip_address, INET_ADDRSTRLEN);
        sprintf(tcp_port, "%d", ntohs(tcp_header->source));
        printf("IP Address: %s\n", ip_address);
        printf("TCP Port: %s\n", tcp_port);
        printf("-----------------------\n");
    }

    close(sockfd);
    return 0;
}