//Gemma-7B DATASET v1.0 Category: Networking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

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

    // Accept a client connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a welcome message
    sprintf(buffer, "Welcome to the server, %s!", "Client");
    write(newsockfd, buffer, strlen(buffer));

    // Receive a message from the client
    read(newsockfd, buffer, BUFFER_SIZE);
    printf("Client: %s\n", buffer);

    // Send a message back to the client
    sprintf(buffer, "Server: Hello, %s!", "Client");
    write(newsockfd, buffer, strlen(buffer));

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}