//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, clientlen, n, pid;
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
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
    listen(sockfd, 10);

    // Client connection loop
    while (1) {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Create a new process for each client
        pid = fork();

        // If the process is successful, the parent continues to listen for clients
        if (pid == 0) {
            // Client communication
            char message[256];
            n = read(newsockfd, message, 256);
            if (n > 0) {
                printf("Client: %s\n", message);
            }
            write(newsockfd, "Hello, client!", 13);
            close(newsockfd);
            exit(0);
        }
    }

    close(sockfd);
    return 0;
}