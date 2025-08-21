//Gemma-7B DATASET v1.0 Category: Chat server ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
    int sockfd, newsockfd, clientfd[MAX_CLIENTS];
    char msg[256], username[256];
    int client_num = 0, i, j;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    bind(sockfd, NULL, 0);

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    while (client_num < MAX_CLIENTS) {
        newsockfd = accept(sockfd, NULL, NULL);
        clientfd[client_num] = newsockfd;
        client_num++;
    }

    // Communicate with clients
    for (i = 0; i < client_num; i++) {
        // Get the client's username
        recv(clientfd[i], username, 256, 0);

        // Send a welcome message to the client
        sprintf(msg, "Welcome, %s!", username);
        send(clientfd[i], msg, strlen(msg) + 1, 0);

        // Have the client say their message
        printf("Client %d: %s\n", i, username);
        getline(msg, 256, stdin);

        // Send the client's message to the other clients
        for (j = 0; j < client_num; j++) {
            if (j != i) {
                send(clientfd[j], msg, strlen(msg) + 1, 0);
            }
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}