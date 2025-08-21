//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, clientlen, pid;
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd == -1) {
        perror("Socket error");
        exit(1);
    }

    // Bind the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind error");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept connections
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd == -1) {
            perror("Accept error");
            continue;
        }

        // Create a new process for each client
        pid = fork();

        // If the process is successful, the parent continues to listen for clients
        if (pid == 0) {
            // Close the client socket
            close(newsockfd);

            // Get the client's message
            char message[256];
            recv(newsockfd, message, 256, 0);

            // Print the client's message
            printf("Client: %s\n", message);

            // Send a response to the client
            char response[256];
            sprintf(response, "Hello, %s!", message);
            send(newsockfd, response, strlen(response), 0);

            // Close the client socket
            close(newsockfd);

            // Exit the process
            exit(0);
        }
    }

    // Close the server socket
    close(sockfd);

    return 0;
}