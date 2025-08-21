//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define SERVER_PORT 8888

int main() {
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, j, k;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    for (i = 0; i < MAX_CLIENTS; i++) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
        if (newsockfd < 0) {
            perror("Error accepting client");
            continue;
        }

        // Send a welcome message to the client
        write(newsockfd, "Welcome to the C Network Topology Mapper!", 44);

        // Receive a message from the client
        read(newsockfd, buffer, 1024);

        // Print the message from the client
        printf("Client: %s\n", buffer);

        // Close the client socket
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}