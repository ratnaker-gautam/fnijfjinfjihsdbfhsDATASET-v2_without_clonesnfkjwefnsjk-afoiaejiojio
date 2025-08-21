//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main() {
    int sockfd, newsockfd, port, clientlen;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (int *) &clientlen);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive client message
    recv(newsockfd, buffer, 1024, 0);
    printf("Client: %s\n", buffer);

    // Send server message
    sprintf(buffer, "Server: Hello, %s!", client_addr.sin_addr.s_addr);
    send(newsockfd, buffer, strlen(buffer) + 1, 0);

    // Close client connection
    close(newsockfd);

    return 0;
}