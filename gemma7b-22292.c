//Gemma-7B DATASET v1.0 Category: Chat server ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 100

int main()
{
    int sockfd, clientfd, maxfd, clients[MAX_CLIENTS];
    fd_set fds;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Set up file descriptors
    maxfd = sockfd;
    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        clients[i] = -1;
    }

    // Wait for clients to connect
    while (1)
    {
        // Set up the fd_set
        FD_ZERO(&fds);
        FD_SET(sockfd, &fds);

        // Wait for a client to connect
        select(maxfd + 1, &fds, NULL, NULL, NULL);

        // Client has connected
        if (FD_ISSET(sockfd, &fds))
        {
            clientfd = accept(sockfd, NULL, NULL);
            clients[clientfd] = clientfd;

            // Send a welcome message to the client
            write(clientfd, "Welcome to the C Chat server!", 34);
        }

        // Client has sent a message
        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (clients[i] != -1 && FD_ISSET(clients[i], &fds))
            {
                read(clients[i], buf, 1024);
                write(clients[i], buf, strlen(buf) + 1);
            }
        }
    }

    return 0;
}