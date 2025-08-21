//Gemma-7B DATASET v1.0 Category: Chat server ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], numClients = 0;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    while (numClients < MAX_CLIENTS) {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("Error accepting client");
            continue;
        }

        // Add client to array
        clientfd[numClients] = newsockfd;
        numClients++;

        // Send welcome message
        write(clientfd[numClients - 1], "Welcome to the chat server!", 34);

        // Receive and broadcast message
        read(clientfd[numClients - 1], buffer, 1024);
        write(clientfd[numClients - 1], buffer, strlen(buffer));

        // Close client connection
        close(clientfd[numClients - 1]);
    }

    // Close the socket
    close(sockfd);

    return 0;
}