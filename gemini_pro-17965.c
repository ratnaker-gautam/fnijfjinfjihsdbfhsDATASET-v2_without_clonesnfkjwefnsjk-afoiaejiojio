//GEMINI-pro DATASET v1.0 Category: Networking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum size of the message buffer
#define BUFFER_SIZE 1024

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    int connfd;
    while ((connfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen)) > 0) {
        // Read the message from the client
        char buffer[BUFFER_SIZE];
        int nread = read(connfd, buffer, BUFFER_SIZE);
        if (nread < 0) {
            perror("read");
            return EXIT_FAILURE;
        }

        // Print the message from the client
        printf("Received message from client: %s\n", buffer);

        // Write the message back to the client
        int nwrite = write(connfd, buffer, nread);
        if (nwrite < 0) {
            perror("write");
            return EXIT_FAILURE;
        }

        // Close the connection
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}