//Gemma-7B DATASET v1.0 Category: Chat server ; Style: brave
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n, port = 8080;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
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

        // Send a welcome message
        write(newsockfd, "Welcome to the C Chat server!", BUFFER_SIZE);

        // Receive client messages
        while (n = read(newsockfd, buffer, BUFFER_SIZE) > 0)
        {
            // Broadcast client messages to other clients
            for (int j = 0; j < MAX_CLIENTS; j++)
            {
                if (clientfd[j] != newsockfd)
                {
                    write(clientfd[j], buffer, n);
                }
            }
        }

        // Close client connection
        close(newsockfd);
    }

    return 0;
}