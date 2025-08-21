//Gemma-7B DATASET v1.0 Category: Client Server Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, clientlen, n;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd == -1) {
        perror("Error creating socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept a client connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd == -1) {
        perror("Error accepting client connection");
        return 1;
    }

    // Receive a message from the client
    n = read(newsockfd, buffer, BUFFER_SIZE);
    if (n == -1) {
        perror("Error reading from client");
        return 1;
    }

    // Print the message to the console
    printf("Client: %s\n", buffer);

    // Send a message to the client
    n = write(newsockfd, "Hello, client!", BUFFER_SIZE);
    if (n == -1) {
        perror("Error writing to client");
        return 1;
    }

    // Close the client connection
    close(newsockfd);

    return 0;
}