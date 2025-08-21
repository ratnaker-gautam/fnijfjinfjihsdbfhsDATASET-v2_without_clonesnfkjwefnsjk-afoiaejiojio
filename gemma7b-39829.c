//Gemma-7B DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n, port = SERVER_PORT;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Send a welcome message to the client
        char message[] = "Welcome to the C Chat server!";
        write(newsockfd, message, strlen(message));

        // Receive client messages
        char buffer[256];
        n = read(newsockfd, buffer, 256);
        if (n > 0)
        {
            // Broadcast the message to other clients
            for (int j = 0; j < MAX_CLIENTS; j++)
            {
                if (clientfd[j] != newsockfd)
                {
                    write(clientfd[j], buffer, n);
                }
            }
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}