//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, port;
    char buffer[1024];
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    sprintf(buffer, "Hello, client!");
    send(newsockfd, buffer, strlen(buffer), 0);

    // Receive a message from the client
    recv(newsockfd, buffer, 1024, 0);
    printf("Client: %s\n", buffer);

    // Close the connection
    close(newsockfd);

    return 0;
}