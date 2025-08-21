//Gemma-7B DATASET v1.0 Category: Email Client ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 1);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a welcome message to the client
    snprintf(buffer, BUFFER_SIZE, "Welcome to the server, %s!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer));

    // Receive a message from the client
    read(newsockfd, buffer, BUFFER_SIZE);
    printf("Client: %s\n", buffer);

    // Send a message back to the client
    snprintf(buffer, BUFFER_SIZE, "Hello, %s!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer));

    // Close the client connection
    close(newsockfd);

    return 0;
}