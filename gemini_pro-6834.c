//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    // Create a socket descriptor
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Configure the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    int connfd;
    while (1) {
        connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Send a message to the client
        char *message = "Hello, client!";
        if (send(connfd, message, strlen(message), 0) == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}