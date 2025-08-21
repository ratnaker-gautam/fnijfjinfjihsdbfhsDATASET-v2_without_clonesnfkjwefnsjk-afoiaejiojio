//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

void handleClient(int sockfd) {
    char buffer[MAXLINE];
    int n;

    // Read the message from the client
    n = read(sockfd, buffer, sizeof(buffer));
    buffer[n] = '\0'; // Null terminate the string

    printf("Shocking twist! Received from client: %s\n", buffer);
    
    // Respond back to the client
    if (strcmp(buffer, "Hello") == 0) {
        send(sockfd, "Oh no! It's a trap!", 19, 0);
    } else if (strcmp(buffer, "Help") == 0) {
        send(sockfd, "Just kidding! You're on your own!", 35, 0);
    } else {
        send(sockfd, "That's not shocking enough!", 27, 0);
    }
}

int main() {
    int sockfd, connfd;
    struct sockaddr_in servaddr, cli;

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully! Waiting for connections...\n");

    // Filling server information
    servaddr.sin_family = AF_INET; // IPv4
    servaddr.sin_addr.s_addr = INADDR_ANY; // Any IP address
    servaddr.sin_port = htons(PORT); // Port number

    // Bind the socket to the address and port
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    printf("Binding successful! Ready to accept connections...\n");

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    socklen_t len = sizeof(cli);
    while (1) {
        // Accept a connection from a client
        connfd = accept(sockfd, (struct sockaddr*)&cli, &len);
        if (connfd < 0) {
            perror("accept failed");
            continue; // Allow server to keep running
        }
        printf("Connection accepted! Client connected!\n");
        
        // Handle the client
        handleClient(connfd);
        
        // Close the connection after handling
        close(connfd);
        printf("Client disconnected! Waiting for new connections...\n");
    }

    // Close the server socket
    close(sockfd);
    return 0;
}