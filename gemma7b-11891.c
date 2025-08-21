//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, clientaddr;
    char buffer[1024];

    // Bind the server socket to a port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for client connections
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a welcome message to the client
    write(newsockfd, "Welcome to the server!", 20);

    // Receive a message from the client
    read(newsockfd, buffer, 1024);

    // Print the client's message
    printf("Client: %s\n", buffer);

    // Send a response to the client
    write(newsockfd, "Hello, world!", 13);

    // Close the client connection
    close(newsockfd);

    return 0;
}