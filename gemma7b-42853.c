//Gemma-7B DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_CLIENTS 10

typedef struct Client {
    int sockfd;
    char name[20];
} Client;

Client clients[MAX_CLIENTS];

int main() {
    int listenfd, clientfd, i, nclients = 0;
    char buffer[1024];

    // Create a socket
    listenfd = socket(AF_INET, SOCK_STREAM, htons(8888));
    if (listenfd == -1) {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    if (bind(listenfd, NULL, 0) == -1) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    while (1) {
        clientfd = accept(listenfd, NULL, NULL);
        if (clientfd == -1) {
            perror("Error accepting client");
            continue;
        }

        // Create a new client structure
        clients[nclients].sockfd = clientfd;
        clients[nclients].name[0] = '\0';

        // Welcome the client
        write(clientfd, "Welcome to the chat server!", 32);

        // Get the client's name
        read(clientfd, clients[nclients].name, 20);

        // Print the client's name
        printf("%s has joined the chat.\n", clients[nclients].name);

        // Add the client to the list of clients
        nclients++;

        // Handle client communications
        while (1) {
            // Read the client's message
            read(clientfd, buffer, 1024);

            // If the client has sent a quit message, close the connection
            if (strcmp(buffer, "quit") == 0) {
                close(clientfd);
                break;
            }

            // Broadcast the client's message to the other clients
            for (i = 0; i < nclients; i++) {
                if (clients[i].sockfd != clientfd) {
                    write(clients[i].sockfd, buffer, 1024);
                }
            }

            // Clear the buffer
            memset(buffer, 0, 1024);
        }

        // Close the client's connection
        close(clientfd);
    }

    return 0;
}