//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];
    int n;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Receive data from client
        n = read(newsockfd, buffer, 1024);
        if (n < 0) {
            perror("Error receiving data");
            close(newsockfd);
            continue;
        }

        // Send data to client
        n = write(newsockfd, buffer, n);
        if (n < 0) {
            perror("Error sending data");
            close(newsockfd);
            continue;
        }

        // Close client connection
        close(newsockfd);
    }

    return 0;
}