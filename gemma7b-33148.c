//Gemma-7B DATASET v1.0 Category: Chat server ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main()
{
    int serverSockfd, clientSockfd[MAX_CLIENTS], newClientSockfd;
    char buf[1024], username[256], message[1024];
    int i, clientNum = 0, isConnected = 0, port = 8080;

    // Create a socket
    serverSockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (serverSockfd == -1)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    if (bind(serverSockfd, NULL, 0) == -1)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        newClientSockfd = accept(serverSockfd, NULL, NULL);
        if (newClientSockfd == -1)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Add the client to the list
        clientSockfd[clientNum++] = newClientSockfd;

        // Send a welcome message to the client
        sprintf(buf, "Welcome to the C Chat Server, %s!", username);
        send(clientSockfd[clientNum - 1], buf, strlen(buf), 0);

        // Set the client as connected
        isConnected = 1;

        // Listen for messages from the client
        while (isConnected)
        {
            // Receive a message from the client
            recv(clientSockfd[clientNum - 1], message, 1024, 0);

            // Broadcast the message to the other clients
            for (i = 0; i < clientNum; i++)
            {
                if (clientSockfd[i] != clientSockfd[clientNum - 1])
                {
                    send(clientSockfd[i], message, strlen(message), 0);
                }
            }

            // Check if the client has disconnected
            if (strcmp(message, "disconnect") == 0)
            {
                // Remove the client from the list
                close(clientSockfd[clientNum - 1]);
                clientSockfd[clientNum - 1] = -1;
                clientNum--;

                // Set the client as disconnected
                isConnected = 0;
            }
        }
    }

    // Close the server socket
    close(serverSockfd);

    return 0;
}