//Gemma-7B DATASET v1.0 Category: Chat server ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8888);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a welcome message to the client
    sprintf(buffer, "Welcome to the C Chat server, %s!", client_addr.sin_addr.s_addr);
    send(newsockfd, buffer, strlen(buffer), 0);

    // Receive a message from the client
    recv(newsockfd, buffer, BUFFER_SIZE, 0);
    printf("Client: %s\n", buffer);

    // Send a message to the client
    sprintf(buffer, "Server: Hello, %s!", client_addr.sin_addr.s_addr);
    send(newsockfd, buffer, strlen(buffer), 0);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}