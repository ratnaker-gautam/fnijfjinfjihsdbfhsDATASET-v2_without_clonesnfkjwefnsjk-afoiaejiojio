//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_NAME "localhost"

int main()
{
    int sockfd, port, n, err, clientlen;
    struct sockaddr_in server_addr, client_addr;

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
    server_addr.sin_addr.s_addr = inet_addr(SERVER_NAME);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        clientlen = sizeof(client_addr);
        if (listen(sockfd, clientlen) < 0)
        {
            perror("Error listening for client");
            exit(1);
        }
        printf("Client connected: %s\n", inet_ntoa(&client_addr.sin_addr));

        // Send a message to the client
        n = write(sockfd, "Hello, world!", 13);
        if (n < 0)
        {
            perror("Error sending message");
            exit(1);
        }

        // Close the client connection
        close(sockfd);
        printf("Client disconnected: %s\n", inet_ntoa(&client_addr.sin_addr));
    }

    return 0;
}