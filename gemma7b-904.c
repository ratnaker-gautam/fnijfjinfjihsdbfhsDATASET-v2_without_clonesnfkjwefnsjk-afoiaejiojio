//Gemma-7B DATASET v1.0 Category: Chat server ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main()
{
    int serverSockfd, clientSockfd, numClients = 0, clientSocketDescriptors[MAX_CLIENTS];
    char buffer[1024];

    // Create a TCP socket
    serverSockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    bind(serverSockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        clientSockfd = accept(serverSockfd, NULL, NULL);

        // Add the client socket descriptor to the list
        clientSocketDescriptors[numClients++] = clientSockfd;

        // Send a welcome message to the client
        send(clientSockfd, "Welcome to the chat server!", 32, 0);

        // Listen for messages from the client
        while (1)
        {
            // Receive a message from the client
            recv(clientSockfd, buffer, 1024, 0);

            // Broadcast the message to all clients
            for (int i = 0; i < numClients; i++)
            {
                if (clientSockfd != clientSocketDescriptors[i])
                {
                    send(clientSocketDescriptors[i], buffer, 1024, 0);
                }
            }

            // Check if the client has disconnected
            if (strcmp(buffer, "quit") == 0)
            {
                // Remove the client from the list
                for (int i = numClients - 1; i >= 0; i--)
                {
                    if (clientSockfd == clientSocketDescriptors[i])
                    {
                        close(clientSocketDescriptors[i]);
                        clientSocketDescriptors[i] = -1;
                        numClients--;
                        break;
                    }
                }
            }
        }

        // Close the client socket
        close(clientSockfd);
    }

    return 0;
}