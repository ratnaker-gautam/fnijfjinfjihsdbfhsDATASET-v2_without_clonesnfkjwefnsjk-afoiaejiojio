//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

int main()
{
    int sockfd, port, n, err, servsockfd;
    struct sockaddr_in servaddr, cliaddr;

    // Define the port number
    port = 8080;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to the port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept a connection
    servsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
    if (servsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    n = write(servsockfd, "Hello, world!", 13);
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Close the connection
    close(servsockfd);

    return 0;
}