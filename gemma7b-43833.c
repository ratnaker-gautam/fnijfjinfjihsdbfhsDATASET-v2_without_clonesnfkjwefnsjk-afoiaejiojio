//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 4096

int main()
{
    int sockfd, newsockfd, clientfd;
    struct sockaddr_in clientSock, serverSock;
    char buffer[MAX_BUFFER_SIZE];

    // Bind socket to port 8080
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for client connections
    listen(sockfd, &clientSock);

    // Accept client connection
    newsockfd = accept(sockfd, &clientSock, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Create a new socket for the client connection
    clientfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (clientfd < 0)
    {
        perror("Error creating client socket");
        exit(1);
    }

    // Connect the client socket to the server
    if (connect(clientfd, (struct sockaddr *)&serverSock, sizeof(serverSock)) < 0)
    {
        perror("Error connecting client socket");
        exit(1);
    }

    // Proxy the data between client and server
    while (1)
    {
        // Read data from client
        int bytesRead = read(newsockfd, buffer, MAX_BUFFER_SIZE);
        if (bytesRead < 0)
        {
            perror("Error reading from client");
            exit(1);
        }

        // Write data to server
        int bytesWritten = write(clientfd, buffer, bytesRead);
        if (bytesWritten < 0)
        {
            perror("Error writing to server");
            exit(1);
        }

        // Check if client has closed connection
        if (bytesRead == 0)
        {
            break;
        }
    }

    // Close client and server sockets
    close(clientfd);
    close(newsockfd);
    close(sockfd);

    return 0;
}