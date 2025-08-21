//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for connections");
        return EXIT_FAILURE;
    }

    // Accept a connection
    int connfd = accept(sockfd, (struct sockaddr *) NULL, NULL);
    if (connfd < 0) {
        perror("Error accepting connection");
        return EXIT_FAILURE;
    }

    // Read the message from the client
    char buffer[256];
    int n = read(connfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Error reading from socket");
        return EXIT_FAILURE;
    }

    // Write the message back to the client
    n = write(connfd, buffer, n);
    if (n < 0) {
        perror("Error writing to socket");
        return EXIT_FAILURE;
    }

    // Close the connection
    close(connfd);
    close(sockfd);

    return EXIT_SUCCESS;
}