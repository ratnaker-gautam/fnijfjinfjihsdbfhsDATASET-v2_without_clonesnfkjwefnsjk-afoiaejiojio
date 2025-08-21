//Gemma-7B DATASET v1.0 Category: Building a HTTP Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];
    int n, i, port, client_port;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Get the client's port
        client_port = ntohs(client_addr.sin_port);

        // Send a welcome message to the client
        sprintf(buffer, "Hello, client %d!", client_port);
        write(newsockfd, buffer, strlen(buffer));

        // Receive data from the client
        n = read(newsockfd, buffer, MAX_BUFFER_SIZE);
        if (n < 0) {
            perror("Error receiving data");
            continue;
        }

        // Print the client's data
        printf("Client %d: %s\n", client_port, buffer);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}