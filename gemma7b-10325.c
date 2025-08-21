//Gemma-7B DATASET v1.0 Category: Chat server ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], numClients = 0;
    char buffer[1024], username[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));

    // Bind the socket to a port
    bind(sockfd, NULL, 0);

    // Listen for clients
    while (1)
    {
        newsockfd = accept(sockfd, NULL, NULL);

        // Increment the number of clients
        numClients++;

        // Create a new client socket
        clientfd[numClients - 1] = newsockfd;

        // Get the client's username
        recv(clientfd[numClients - 1], username, 256, NULL);

        // Send a welcome message to the client
        sprintf(buffer, "Welcome, %s!", username);
        send(clientfd[numClients - 1], buffer, strlen(buffer) + 1, NULL);

        // Listen for messages from the client
        while (1)
        {
            // Receive a message from the client
            recv(clientfd[numClients - 1], buffer, 1024, NULL);

            // Broadcast the message to all clients
            for (int i = 0; i < numClients; i++)
            {
                if (clientfd[i] != clientfd[numClients - 1])
                {
                    send(clientfd[i], buffer, strlen(buffer) + 1, NULL);
                }
            }

            // Check if the client has disconnected
            if (strcmp(buffer, "disconnect") == 0)
            {
                // Disconnect the client
                close(clientfd[numClients - 1]);

                // Decrement the number of clients
                numClients--;

                // Break out of the loop
                break;
            }
        }

        // Close the client socket
        close(clientfd[numClients - 1]);
    }

    return 0;
}