//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, pid;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 10);

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Fork a child process
    pid = fork();
    if (pid < 0) {
        perror("Error forking child process");
        exit(1);
    }

    // Child process
    if (pid == 0) {
        // Close the listening socket
        close(sockfd);

        // Receive the message from the client
        recv(newsockfd, buffer, BUFFER_SIZE, 0);

        // Print the message
        printf("Client: %s\n", buffer);

        // Send a message back to the client
        strcpy(buffer, "Hello, client!");
        send(newsockfd, buffer, BUFFER_SIZE, 0);

        // Close the client socket
        close(newsockfd);

        // Exit the child process
        exit(0);
    }

    // Parent process
    // Close the client socket
    close(newsockfd);

    // Wait for the child process to complete
    wait(NULL);

    // Exit the parent process
    exit(0);
}