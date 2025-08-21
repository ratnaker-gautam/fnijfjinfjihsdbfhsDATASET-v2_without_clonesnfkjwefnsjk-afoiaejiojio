//Gemma-7B DATASET v1.0 Category: Networking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept a client
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Receive data from client
    recv(newsockfd, buffer, BUFFER_SIZE, 0);

    // Print data received from client
    printf("Client: %s\n", buffer);

    // Send data to client
    sprintf(buffer, "Hello, %s!", buffer);
    send(newsockfd, buffer, strlen(buffer) + 1, 0);

    // Close client socket
    close(newsockfd);

    // Close server socket
    close(sockfd);

    return 0;
}