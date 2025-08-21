//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

void handle_client(int sockfd) {
    char buffer[MAX_BUFFER_SIZE];
    int nread, nwrite;

    // Read data from client
    nread = read(sockfd, buffer, MAX_BUFFER_SIZE);
    if (nread == -1) {
        perror("Error reading from client");
        close(sockfd);
        return;
    }

    // Write data to client
    nwrite = write(sockfd, buffer, nread);
    if (nwrite == -1) {
        perror("Error writing to client");
        close(sockfd);
        return;
    }

    // Close connection
    close(sockfd);
}

int main() {
    int sockfd, clientfd;
    struct sockaddr_in sock_addr;
    sock_addr.sin_port = htons(8080);
    sock_addr.sin_family = AF_INET;

    // Bind socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd == -1) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for client connections
    while (1) {
        clientfd = accept(sockfd, NULL, NULL);
        if (clientfd == -1) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle client connection
        handle_client(clientfd);
    }

    return 0;
}