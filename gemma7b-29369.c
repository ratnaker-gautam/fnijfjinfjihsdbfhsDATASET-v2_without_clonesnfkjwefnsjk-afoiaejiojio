//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <netdb.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n, port, clients = 0;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Bind to a port
    port = 8888;
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    while (clients < MAX_CLIENTS)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        clients++;

        // Send a welcome message to the client
        sprintf(buffer, "Welcome to the port scanner, client %d!", clients);
        write(newsockfd, buffer, strlen(buffer));

        // Receive the client's port scan request
        read(newsockfd, buffer, 1024);
        printf("Client %d: Scan request: %s\n", clients, buffer);

        // Perform the port scan
        for (i = 1; i <= 1024; i++)
        {
            n = scanPort(newsockfd, i);
            if (n > 0)
            {
                sprintf(buffer, "Port %d is open!\n", i);
                write(newsockfd, buffer, strlen(buffer));
            }
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}

int scanPort(int sockfd, int port)
{
    char buffer[1024];
    struct sockaddr_in client_addr;
    int n, clientfd;

    clientfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (clientfd < 0)
    {
        perror("Error creating client socket");
        return -1;
    }

    client_addr.sin_port = htons(port);
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    n = connect(clientfd, (struct sockaddr *)&client_addr, sizeof(client_addr));
    if (n < 0)
    {
        perror("Error connecting to client");
        close(clientfd);
        return -1;
    }

    return 1;
}