//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, clientlen, n, i;
    char buffer[1024], msg[1024], username[256];
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Binding the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listening for clients
    listen(sockfd, clientlen);

    // Client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
        perror("Error accepting client");
        exit(1);
    }

    // Receive client message
    n = recv(newsockfd, buffer, 1024, 0);
    if (n < 0) {
        perror("Error receiving message");
        exit(1);
    }

    // Process client message
    printf("Client: %s\n", buffer);

    // Send a response
    sprintf(msg, "Hello, %s!", buffer);
    n = send(newsockfd, msg, strlen(msg) + 1, 0);
    if (n < 0) {
        perror("Error sending message");
        exit(1);
    }

    // Close client connection
    close(newsockfd);

    return 0;
}