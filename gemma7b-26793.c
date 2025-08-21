//Gemma-7B DATASET v1.0 Category: Networking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 1);

    // Accept a connection
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    int clientfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (clientfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    snprintf(buf, 1024, "Hello, world!");
    write(clientfd, buf, strlen(buf) + 1);

    // Close the connection
    close(clientfd);

    return 0;
}