//Gemma-7B DATASET v1.0 Category: Firewall ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], numClients = 0;
    char msg[256], username[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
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

        // Add the client to the list
        clientfd[numClients++] = newsockfd;

        // Get the client's username
        recv(clientfd[numClients - 1], username, 256, 0);
        printf("Client %d connected: %s\n", numClients - 1, username);

        // Send a welcome message to the client
        sprintf(msg, "Welcome to the chat, %s!", username);
        send(clientfd[numClients - 1], msg, strlen(msg), 0);

        // Listen for messages from the client
        while (1)
        {
            // Receive a message from the client
            recv(clientfd[numClients - 1], msg, 256, 0);

            // Print the message to the console
            printf("%s: %s\n", username, msg);

            // Send the message to the other clients
            for (int i = 0; i < numClients; i++)
            {
                if (clientfd[i] != clientfd[numClients - 1])
                {
                    send(clientfd[i], msg, strlen(msg), 0);
                }
            }

            // Check if the client has disconnected
            if (strcmp(msg, "disconnect") == 0)
            {
                // Remove the client from the list
                for (int i = numClients - 1; i >= 0; i--)
                {
                    if (clientfd[i] == clientfd[numClients - 1])
                    {
                        clientfd[i] = -1;
                        numClients--;
                        break;
                    }
                }

                // Print a message to the console
                printf("Client %d disconnected\n", numClients - 1);
                break;
            }
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}