//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: all-encompassing
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PACKET_SIZE 1000
#define BUF_SIZE 4096

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Create a buffer
    char buffer[BUF_SIZE];
    bzero(buffer, BUF_SIZE);

    // Set up a struct to store the packet
    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(80);
    dest_addr.sin_addr.s_addr = INADDR_ANY;

    int dest_len = sizeof(dest_addr);

    // Set up a struct to store the packet
    struct sockaddr_in source_addr;
    bzero((char*)&source_addr, sizeof(source_addr));

    int source_len = sizeof(source_addr);

    // Bind the socket to a port
    if (bind(sockfd, (struct sockaddr*)&dest_addr, dest_len) == -1) {
        perror("bind");
        return 1;
    }

    // Loop forever
    while (1) {
        // Receive the packet
        ssize_t bytes_recv = recvfrom(sockfd, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr*)&source_addr, &source_len);
        if (bytes_recv == -1) {
            perror("recvfrom");
            return 1;
        }

        // Print the packet contents
        printf("Source IP: %s\n", inet_ntoa(source_addr.sin_addr));
        printf("Packet Contents: %s\n", buffer);

        // Clean up
        bzero(buffer, BUF_SIZE);
        bzero((char*)&source_addr, sizeof(source_addr));
    }

    // Close the socket
    close(sockfd);
    return 0;
}