//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define PORT_NUMBER 8080

int main()
{
    int sockfd, newsockfd, portno;
    struct sockaddr_in servaddr, clientaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT_NUMBER));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_port = htons(PORT_NUMBER);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send a message to the client
    portno = ntohs(clientaddr.sin_port);
    fprintf(stderr, "Client connected from port %d\n", portno);
    write(newsockfd, "Hello, world!", 13);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}