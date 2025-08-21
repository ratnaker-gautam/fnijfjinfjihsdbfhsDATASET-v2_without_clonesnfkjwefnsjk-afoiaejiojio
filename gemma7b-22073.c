//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, port, clientlen;
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Client communication
    char message[256];
    printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
    while (1)
    {
        // Receive message from client
        recv(newsockfd, message, 256, 0);

        // Check if client has sent end message
        if (strcmp(message, "end") == 0)
        {
            break;
        }

        // Send message back to client
        printf("Client: %s\n", message);
        send(newsockfd, message, strlen(message) + 1, 0);
    }

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}