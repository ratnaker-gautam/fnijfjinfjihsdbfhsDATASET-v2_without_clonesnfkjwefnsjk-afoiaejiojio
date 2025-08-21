//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: light-weight
/*
 * drone_remote.c
 *
 * Simple Drone Remote Control program
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main() {
    int sockfd, new_fd, n;
    struct sockaddr_in server_addr, client_addr;
    socklen_t sin_size;
    char buffer[MAX_BUF_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int enable = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen on the socket
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Drone Remote Control listening on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        sin_size = sizeof(client_addr);
        new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &sin_size);
        if (new_fd == -1) {
            perror("accept failed");
            continue;
        }

        // Handle incoming messages
        while ((n = recv(new_fd, buffer, MAX_BUF_SIZE, 0)) > 0) {
            // Send a response
            send(new_fd, buffer, n, 0);
        }

        // Close the connection
        if (n < 0) {
            perror("recv failed");
        }

        close(new_fd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}