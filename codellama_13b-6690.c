//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: intelligent
/*
 * A simple C chat server example
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

int main() {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t sin_size = sizeof(struct sockaddr_in);
    char buffer[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Bind socket to address
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", 8080);

    while (1) {
        // Accept incoming connection
        new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &sin_size);
        if (new_fd < 0) {
            perror("accept failed");
            exit(1);
        }

        // Handle incoming message
        bzero(buffer, BUF_SIZE);
        if (read(new_fd, buffer, BUF_SIZE) < 0) {
            perror("read failed");
            exit(1);
        }
        printf("Received message: %s\n", buffer);

        // Echo message back to client
        if (write(new_fd, buffer, strlen(buffer)) < 0) {
            perror("write failed");
            exit(1);
        }

        // Close connection
        close(new_fd);
    }

    return 0;
}