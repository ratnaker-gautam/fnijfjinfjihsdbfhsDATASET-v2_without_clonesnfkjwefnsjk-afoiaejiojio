//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: energetic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int sockfd, newsockfd, port, clientlen;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Listening port
    port = 8888;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    clientlen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Send a message to the client
    snprintf(buffer, 1024, "Hello, client! You are connected to port %d", port);
    write(newsockfd, buffer, strlen(buffer) + 1);

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}