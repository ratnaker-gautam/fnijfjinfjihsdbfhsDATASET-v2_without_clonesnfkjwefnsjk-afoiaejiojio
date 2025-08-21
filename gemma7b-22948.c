//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: grateful
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>

int main() {
    int sockfd, newsockfd, port, i, n, server_port = 8080;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(server_port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        return 1;
    }

    // Send a message to the client
    n = write(newsockfd, "Hello, client!", 13);
    if (n < 0) {
        perror("Error sending message");
        return 1;
    }

    // Receive a message from the client
    n = read(newsockfd, buffer, 1024);
    if (n < 0) {
        perror("Error receiving message");
        return 1;
    }

    // Print the client's message
    printf("Client: %s\n", buffer);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}