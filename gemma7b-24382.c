//Gemma-7B DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    // Communicate with the client
    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
    while (1) {
        // Receive a message from the client
        int bytes_received = recv(newsockfd, buffer, 1024, 0);
        if (bytes_received < 0) {
            perror("Error receiving message");
            break;
        }

        // Print the message to the console
        printf("Client: %s\n", buffer);

        // Send a message back to the client
        int bytes_sent = send(newsockfd, buffer, bytes_received, 0);
        if (bytes_sent < 0) {
            perror("Error sending message");
            break;
        }

        // Check if the client has disconnected
        if (bytes_received == 0) {
            break;
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}