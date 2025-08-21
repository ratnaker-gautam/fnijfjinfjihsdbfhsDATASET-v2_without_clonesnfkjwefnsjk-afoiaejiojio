//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 10);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive data from the client
    int num_bytes = recv(newsockfd, buffer, 1024, 0);
    if (num_bytes < 0) {
        perror("Error receiving data");
        exit(1);
    }

    // Send data to the client
    num_bytes = send(newsockfd, buffer, num_bytes, 0);
    if (num_bytes < 0) {
        perror("Error sending data");
        exit(1);
    }

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}