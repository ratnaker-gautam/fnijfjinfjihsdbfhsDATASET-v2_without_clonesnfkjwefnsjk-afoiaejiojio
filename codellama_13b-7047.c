//Code Llama-13B DATASET v1.0 Category: Networking ; Style: systematic
/*
 * This program implements a simple server that listens on a port and sends a message to
 * any client that connects.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Initialize the server address
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", ntohs(server_addr.sin_port));

    // Accept incoming connections
    while (1) {
        new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &client_len);
        if (new_fd < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("New connection from %s\n", inet_ntoa(client_addr.sin_addr));

        // Send a message to the client
        send(new_fd, "Hello, client!", 14, 0);

        // Close the connection
        close(new_fd);
    }

    return 0;
}