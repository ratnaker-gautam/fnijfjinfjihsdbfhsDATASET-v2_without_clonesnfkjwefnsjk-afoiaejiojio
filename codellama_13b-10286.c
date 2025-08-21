//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: creative
/*
 *  Created by [Your Name]
 *  Date: [Date]
 *  Purpose: A unique C Client Server Application example program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 8080
#define MAX_BUF 1024

int main() {
    int sockfd, connfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_BUF];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    if ((connfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive incoming messages
    while (1) {
        if (recv(connfd, buffer, MAX_BUF, 0) < 0) {
            perror("Receive failed");
            exit(EXIT_FAILURE);
        }
        printf("Received message: %s\n", buffer);
    }

    // Send response
    if (send(connfd, "Hello, client!", 14, 0) < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }

    // Close connection
    close(connfd);
    close(sockfd);

    return 0;
}