//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 4096

int main() {
    int sockfd, newsockfd, client_fd;
    struct sockaddr_in client_addr, server_addr;
    char buffer[MAX_BUFFER_SIZE];
    int n, port = 8080;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 10);

    // Client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    // Data transfer
    client_fd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (client_fd < 0) {
        perror("Error creating client socket");
        exit(1);
    }

    // Proxy connection
    if (connect(client_fd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("Error connecting to client");
        exit(1);
    }

    // Transfer data
    n = read(newsockfd, buffer, MAX_BUFFER_SIZE);
    if (n > 0) {
        write(client_fd, buffer, n);
    }

    // Close connections
    close(client_fd);
    close(newsockfd);
    close(sockfd);

    return 0;
}