//Gemma-7B DATASET v1.0 Category: Networking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, port, client_len;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    port = SERVER_PORT;
    listen(sockfd, &client_len);

    // Accept a client connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a welcome message to the client
    write(newsockfd, "Welcome to the server!", 20);

    // Receive a message from the client
    read(newsockfd, buffer, 1024);

    // Print the message from the client
    printf("Client: %s\n", buffer);

    // Send a response to the client
    write(newsockfd, "Hello, client!", 16);

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}