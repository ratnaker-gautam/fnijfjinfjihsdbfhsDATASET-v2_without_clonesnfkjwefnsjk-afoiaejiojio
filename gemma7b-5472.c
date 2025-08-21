//Gemma-7B DATASET v1.0 Category: Chat server ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd, client_fd[MAX_CLIENTS], i;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept clients
    for (i = 0; i < MAX_CLIENTS; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Send a welcome message to the client
        write(newsockfd, "Welcome to the C Chat Server!", 34);

        // Receive a message from the client
        read(newsockfd, buffer, 1024);

        // Print the message to the console
        printf("Client: %s: %s\n", client_addr.sin_addr.s_addr, buffer);

        // Close the client socket
        close(newsockfd);
    }

    return 0;
}