//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, j, n;
    char buffer[1024], username[256], message[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    listen(sockfd, MAX_CLIENTS);

    for (i = 0; i < MAX_CLIENTS; i++) {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        clientfd[i] = newsockfd;

        // Get the client's username
        read(clientfd[i], username, 256);

        // Send a welcome message to the client
        sprintf(buffer, "Welcome, %s!", username);
        write(clientfd[i], buffer, strlen(buffer) + 1);

        // Listen for messages from the client
        while (1) {
            // Receive the client's message
            read(clientfd[i], message, 1024);

            // Broadcast the message to the other clients
            for (j = 0; j < MAX_CLIENTS; j++) {
                if (clientfd[j] != clientfd[i]) {
                    write(clientfd[j], message, strlen(message) + 1);
                }
            }

            // Check if the client has disconnected
            if (strcmp(message, "quit") == 0) {
                break;
            }
        }

        // Close the client's connection
        close(clientfd[i]);
    }

    return 0;
}