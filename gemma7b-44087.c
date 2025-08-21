//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#define PORT 8888
#define MAX_CLIENTS 10

typedef struct ClientData {
    char name[20];
    int sockfd;
} ClientData;

ClientData clients[MAX_CLIENTS];

void handleClient(int clientfd) {
    char msg[256];

    // Receive message from client
    recv(clientfd, msg, 256, 0);

    // Print message to console
    printf("%s: %s\n", clients[clientfd].name, msg);

    // Send message back to client
    send(clientfd, msg, 256, 0);
}

int main() {
    int sockfd, clientfd, i;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

    // Listen for clients
    for (i = 0; i < MAX_CLIENTS; i++) {
        clients[i].sockfd = -1;
    }

    while (1) {
        // Accept a client connection
        clientfd = accept(sockfd, NULL, NULL);

        // Add client to list
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == -1) {
                clients[i].sockfd = clientfd;
                strcpy(clients[i].name, "Client");
                break;
            }
        }

        // Handle client
        handleClient(clientfd);

        // Close client connection
        close(clientfd);
    }

    return 0;
}