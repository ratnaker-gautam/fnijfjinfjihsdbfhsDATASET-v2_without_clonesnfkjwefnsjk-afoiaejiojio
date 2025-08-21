//Gemma-7B DATASET v1.0 Category: Chat server ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, port, numClients = 0;
    char buffer[1024], clientName[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, MAX_CLIENTS);

    // Accept connections
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&clientfd[i], NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Get client name
        memset(clientName, 0, 256);
        recv(newsockfd, clientName, 256, 0);

        // Welcome client
        printf("Client %s connected.\n", clientName);

        // Send a message to the client
        sprintf(buffer, "Hello, %s!", clientName);
        send(newsockfd, buffer, strlen(buffer), 0);

        // Close the connection
        close(newsockfd);
        numClients++;
    }

    // Close the socket
    close(sockfd);

    // Number of clients connected
    printf("Number of clients connected: %d\n", numClients);

    return 0;
}