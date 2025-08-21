//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENT_CONN 10

int main()
{
    int sockfd, newsockfd, clientlen, pid;
    struct sockaddr_in servaddr, clientaddr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENT_CONN);

    // Accept client connections
    while (1)
    {
        // Get the client's address and socket descriptor
        clientlen = sizeof(clientaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Create a new process for each client
        pid = fork();

        // If the process is successful, the parent continues to listen for clients
        if (pid == 0)
        {
            // Close the client socket
            close(newsockfd);

            // Get the client's message
            memset(buffer, 0, 1024);
            read(newsockfd, buffer, 1024);

            // Echo the client's message back to the client
            write(newsockfd, buffer, strlen(buffer));

            // Exit the process
            exit(0);
        }

        // Close the client socket
        close(newsockfd);
    }

    return 0;
}