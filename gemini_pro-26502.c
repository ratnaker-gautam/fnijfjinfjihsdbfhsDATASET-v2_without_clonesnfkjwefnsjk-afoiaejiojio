//GEMINI-pro DATASET v1.0 Category: Networking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// Chat server
int main() {
    int sockfd, connfd, len;
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    len = sizeof(cliaddr);
    connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (connfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Send a welcome message to the client
    char *welcome_msg = "Welcome to the chat server!\n";
    if (send(connfd, welcome_msg, strlen(welcome_msg), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Receive messages from the client
    while (1) {
        char buffer[MAXLINE];
        memset(buffer, 0, MAXLINE);
        if (recv(connfd, buffer, MAXLINE, 0) <= 0) {
            perror("recv failed");
            break;
        }
        printf("Client: %s", buffer);

        // Send a message to the client
        char *response_msg = "Thank you for your message!\n";
        if (send(connfd, response_msg, strlen(response_msg), 0) < 0) {
            perror("send failed");
            break;
        }
    }

    // Close the connection
    close(connfd);
    close(sockfd);

    return 0;
}