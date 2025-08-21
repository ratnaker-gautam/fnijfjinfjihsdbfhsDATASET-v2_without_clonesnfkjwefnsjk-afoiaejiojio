//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    char buffer[MAX_PACKET_SIZE];
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    while (1) {
        // Receive a packet from the client
        n = recvfrom(sockfd, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&client_addr, &client_len);
        if (n < 0) {
            perror("Error receiving packet");
            exit(1);
        }

        // Print the packet contents
        printf("Received packet from client %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        printf("Packet contents: %s\n", buffer);

        // Send a response to the client
        n = sendto(sockfd, "Hello, client!", 13, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (n < 0) {
            perror("Error sending response");
            exit(1);
        }
    }

    return 0;
}