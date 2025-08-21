//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
    int sockfd, newsockfd, client_fd[MAX_CLIENTS], i, n, port = 8080;
    char msg[1024], client_name[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    for (i = 0; i < MAX_CLIENTS; i++) {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd == -1) {
            perror("Error accepting client");
            continue;
        }

        // Get the client's name
        getpeername(newsockfd, client_name, sizeof(client_name));

        // Send a welcome message to the client
        sprintf(msg, "Welcome to the server, %s!", client_name);
        write(newsockfd, msg, strlen(msg));

        // Receive a message from the client
        n = read(newsockfd, msg, 1024);

        // Print the client's message
        printf("Client: %s, Message: %s\n", client_name, msg);

        // Close the client's socket
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}