//Gemma-7B DATASET v1.0 Category: Networking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in server_addr, client_addr;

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
    while (1)
    {
        // Accept a client connection
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Send a welcome message to the client
        char message[] = "Welcome to the server!";
        write(newsockfd, message, sizeof(message));

        // Receive a message from the client
        char buffer[BUFFER_SIZE];
        read(newsockfd, buffer, BUFFER_SIZE);

        // Print the client's message
        printf("Client: %s\n", buffer);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}