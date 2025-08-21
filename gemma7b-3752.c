//Gemma-7B DATASET v1.0 Category: Chat server ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, client_fd[MAX_CLIENTS], i, n, port = 5000;
    char msg[1024], username[256];

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in my_addr;
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Get the client's username
        recv(newsockfd, username, 256, 0);

        // Send a welcome message to the client
        sprintf(msg, "Welcome, %s!", username);
        send(newsockfd, msg, strlen(msg), 0);

        // Have the client send a message
        recv(newsockfd, msg, 1024, 0);

        // Broadcast the message to all clients
        for (i = 0; i < MAX_CLIENTS; i++)
        {
            if (client_fd[i] > 0 && client_fd[i] != newsockfd)
            {
                send(client_fd[i], msg, strlen(msg), 0);
            }
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}