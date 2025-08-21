//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, portno = 8080, clilen;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    if (bind(sockfd, (struct sockaddr *)NULL, sizeof(portno)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    while (1)
    {
        // Accept a connection
        newsockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Send a welcome message
        write(newsockfd, "Welcome to the server!", 23);

        // Receive a message from the client
        clilen = read(newsockfd, buffer, 1024);
        if (clilen < 0)
        {
            perror("Error reading message");
            continue;
        }

        // Print the message from the client
        printf("Client: %s\n", buffer);

        // Send a response to the client
        write(newsockfd, "Hello, world!", 13);

        // Close the connection
        close(newsockfd);
    }

    return 0;
}