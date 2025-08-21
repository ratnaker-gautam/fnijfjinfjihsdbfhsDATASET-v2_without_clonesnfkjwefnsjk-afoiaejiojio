//Gemma-7B DATASET v1.0 Category: Networking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

int main() {
    int sockfd, newsockfd, portno = 8888;
    char buffer[1024];
    struct sockaddr_in serv_addr, client_addr;
    int client_len, numbytes;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 1);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a message to the client
    snprintf(buffer, 1024, "Hello, world!");
    numbytes = send(newsockfd, buffer, strlen(buffer), 0);
    if (numbytes < 0) {
        perror("Error sending message");
        exit(1);
    }

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}