//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define MAX_PACKET_SIZE 1024

int main() {
    int sockfd, sin_len, recv_len, packet_size;
    struct sockaddr_in sin;
    char packet[MAX_PACKET_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    sin.sin_family = AF_INET;
    sin.sin_port = htons(5000);
    if (bind(sockfd, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for packets
    while (1) {
        // Receive a packet
        sin_len = sizeof(sin);
        recv_len = recvfrom(sockfd, packet, MAX_PACKET_SIZE, 0, (struct sockaddr *)&sin, &sin_len);

        // Check if the packet was received successfully
        if (recv_len > 0) {
            // Print the packet size
            packet_size = recv_len;
            printf("Packet size: %d bytes\n", packet_size);

            // Print the packet contents
            printf("Packet contents: %s\n", packet);
        } else {
            perror("Error receiving packet");
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}