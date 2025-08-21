//Gemma-7B DATASET v1.0 Category: Chat server ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 256

int main() {
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a welcome message to the client
    write(newsockfd, "Welcome to the C Chat Server!", BUFFER_SIZE);

    // Receive a message from the client
    read(newsockfd, buffer, BUFFER_SIZE);
    printf("Client: %s\n", buffer);

    // Send a message to the client
    write(newsockfd, "Hello, client!", BUFFER_SIZE);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}