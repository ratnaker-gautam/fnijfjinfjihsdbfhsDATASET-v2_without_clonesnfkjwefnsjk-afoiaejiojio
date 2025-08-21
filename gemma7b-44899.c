//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int sockfd, port, n;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 10);

    // Accept a connection
    struct sockaddr_in clientaddr;
    socklen_t clientlen = sizeof(clientaddr);
    int clientfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);

    // Send a message to the client
    n = write(clientfd, "Hello, world!", 13);
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Close the connection
    close(clientfd);

    // Close the socket
    close(sockfd);

    return 0;
}