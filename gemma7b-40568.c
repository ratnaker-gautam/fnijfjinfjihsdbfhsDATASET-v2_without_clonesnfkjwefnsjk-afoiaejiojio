//Gemma-7B DATASET v1.0 Category: Chat server ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_Clients 10

int main() {

    int sockfd, newsockfd, port, clients[MAX_Clients], i;
    char msg[256], username[256];

    // Bind to a port
    port = 8888;
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("Error accepting client");
            continue;
        }

        // Get client username
        recv(newsockfd, username, 256, 0);

        // Send welcome message
        sprintf(msg, "Welcome, %s!", username);
        send(newsockfd, msg, strlen(msg), 0);

        // Handle client communication
        while (1) {
            // Receive client message
            recv(newsockfd, msg, 256, 0);

            // Check if client has sent "exit" message
            if (strcmp(msg, "exit") == 0) {
                break;
            }

            // Broadcast message to other clients
            for (i = 0; i < MAX_Clients; i++) {
                if (clients[i] != newsockfd) {
                    send(clients[i], msg, strlen(msg), 0);
                }
            }

            // Send confirmation message
            sprintf(msg, "Message received from %s: %s", username, msg);
            send(newsockfd, msg, strlen(msg), 0);
        }

        // Close client connection
        close(newsockfd);
    }

    return 0;
}