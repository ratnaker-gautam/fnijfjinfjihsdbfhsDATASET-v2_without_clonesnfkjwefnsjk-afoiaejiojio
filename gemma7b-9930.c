//Gemma-7B DATASET v1.0 Category: Chat server ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 100

int main()
{
    int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n, port = 8080;
    char msg[256], username[256], server_name[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    printf("Server listening on port %d...\n", port);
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
        printf("Client %s has connected.\n", username);

        // Send a welcome message to the client
        strcpy(msg, "Welcome, ");
        strcat(msg, username);
        send(newsockfd, msg, strlen(msg), 0);

        // Create a list of clients
        for (i = 0; i < MAX_CLIENTS; i++)
        {
            clientfd[i] = newsockfd;
        }

        // Broadcast a message to all clients
        n = 0;
        for (i = 0; i < MAX_CLIENTS; i++)
        {
            if (clientfd[i] != newsockfd)
            {
                strcpy(msg, "Message from ");
                strcat(msg, username);
                strcat(msg, ": ");
                getline(msg, 256, stdin);
                send(clientfd[i], msg, strlen(msg), 0);
            }
        }

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}