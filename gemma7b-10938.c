//Gemma-7B DATASET v1.0 Category: Chat server ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main() {
    int sockfd, newsockfd, clientfd[MAX_CLIENTS];
    char message[256], username[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    bind(sockfd, NULL, 0);

    // Listen for clients
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, NULL, NULL);

        // Get the client's username
        recv(newsockfd, username, 256, 0);

        // Send a welcome message to the client
        sprintf(message, "Welcome, %s!", username);
        send(newsockfd, message, strlen(message), 0);

        // Listen for client messages
        while (1) {
            // Receive a message from the client
            recv(newsockfd, message, 256, 0);

            // Check if the client has sent an exit message
            if (strcmp(message, "exit") == 0) {
                break;
            }

            // Broadcast the message to other clients
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clientfd[i] != newsockfd) {
                    send(clientfd[i], message, strlen(message), 0);
                }
            }

            // Send a confirmation message to the client
            sprintf(message, "Message received from %s", username);
            send(newsockfd, message, strlen(message), 0);
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}