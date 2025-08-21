//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, port, clientlen, n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Send a welcome message to the client
        n = write(newsockfd, "Welcome to the server!", 20);
        if (n < 0) {
            perror("Error sending message");
            close(newsockfd);
            continue;
        }

        // Receive a message from the client
        n = read(newsockfd, buffer, BUFFER_SIZE);
        if (n < 0) {
            perror("Error receiving message");
            close(newsockfd);
            continue;
        }

        // Print the message from the client
        printf("Client: %s\n", buffer);

        // Send a response to the client
        n = write(newsockfd, "Hello, client!", 16);
        if (n < 0) {
            perror("Error sending message");
            close(newsockfd);
            continue;
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}