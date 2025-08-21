//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 4096

int main()
{
    int sockfd, newsockfd, clientfd;
    struct sockaddr_in client_addr, server_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Bind to port 8080
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, &client_addr);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Create a new socket for the client
    clientfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (clientfd < 0)
    {
        perror("Error creating client socket");
        exit(1);
    }

    // Connect to the client
    if (connect(clientfd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0)
    {
        perror("Error connecting to client");
        exit(1);
    }

    // Transfer data between the client and the server
    while (1)
    {
        int bytes_read = read(newsockfd, buffer, MAX_BUFFER_SIZE);
        if (bytes_read == 0)
        {
            break;
        }

        write(clientfd, buffer, bytes_read);
    }

    // Close the client socket
    close(clientfd);

    // Close the new socket
    close(newsockfd);

    return 0;
}