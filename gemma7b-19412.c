//Gemma-7B DATASET v1.0 Category: Chat server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
    int sockfd, newsockfd, client_fd[MAX_CLIENTS], i, n, max_clients = 0;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Add the client to the list
        client_fd[max_clients++] = newsockfd;

        // Send a welcome message to the client
        write(newsockfd, "Welcome to the chat server!", 25);

        // Listen for client messages
        while (1) {
            // Receive a message from the client
            n = read(newsockfd, buffer, 1024);
            if (n < 0) {
                perror("Error receiving message");
                break;
            }

            // Broadcast the message to other clients
            for (i = 0; i < max_clients; i++) {
                if (client_fd[i] != newsockfd) {
                    write(client_fd[i], buffer, n);
                }
            }

            // Check if the client has disconnected
            if (n == 0) {
                break;
            }
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}