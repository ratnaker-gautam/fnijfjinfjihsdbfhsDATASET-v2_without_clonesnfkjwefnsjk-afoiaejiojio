//Gemma-7B DATASET v1.0 Category: Chat server ; Style: curious
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8888);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        return 1;
    }

    // Send a welcome message to the client
    snprintf(buffer, 1024, "Welcome to the C Chat Server, %s!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer) + 1);

    // Receive a message from the client
    read(newsockfd, buffer, 1024);
    printf("Client: %s\n", buffer);

    // Send a message to the client
    snprintf(buffer, 1024, "Server: Hello, %s!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer) + 1);

    // Close the client connection
    close(newsockfd);

    return 0;
}