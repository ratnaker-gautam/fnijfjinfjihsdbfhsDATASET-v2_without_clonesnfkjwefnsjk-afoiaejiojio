//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8888
#define MAX_CLIENTS 10

int main()
{
    int serverSockfd, clientSockfd[MAX_CLIENTS], newClientSockfd;
    char msg[1024], clientName[256];
    int clientNum = 0, i, j, msgLen;

    // Create a socket for the server
    serverSockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (serverSockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    if (bind(serverSockfd, NULL, 0) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    for (;;)
    {
        // Accept a client connection
        newClientSockfd = accept(serverSockfd, NULL, NULL);
        if (newClientSockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Get the client's name
        recv(newClientSockfd, clientName, 256, 0);

        // Print the client's name
        printf("Client %s connected.\n", clientName);

        // Create a socket for each client
        clientSockfd[clientNum] = newClientSockfd;
        clientNum++;

        // Send a welcome message to the client
        strcpy(msg, "Welcome to the chat!");
        send(clientSockfd[clientNum], msg, strlen(msg), 0);

        // Start a loop to listen for messages from the client
        for (;;)
        {
            // Receive a message from the client
            msgLen = recv(clientSockfd[clientNum], msg, 1024, 0);

            // If the client has sent a message, print it to the server
            if (msgLen > 0)
            {
                printf("%s: %s\n", clientName, msg);
            }

            // If the client has disconnected, close the socket
            if (msgLen == 0)
            {
                close(clientSockfd[clientNum]);
                printf("Client %s disconnected.\n", clientName);
                break;
            }
        }
    }

    // Close the server socket
    close(serverSockfd);

    return 0;
}