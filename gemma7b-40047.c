//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive client message
    memset(buffer, 0, 1024);
    int bytes_received = recv(newsockfd, buffer, 1024, 0);
    if (bytes_received < 0)
    {
        perror("Error receiving client message");
        exit(1);
    }

    // Print client message
    printf("Client: %s\n", buffer);

    // Send a response
    memset(buffer, 0, 1024);
    snprintf(buffer, 1024, "Server: Hello, %s!", buffer);
    send(newsockfd, buffer, strlen(buffer), 0);

    // Close client connection
    close(newsockfd);

    // Close server socket
    close(sockfd);

    return 0;
}