//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define HOST_NAME "192.168.1.1"
#define PORT_NUMBER 8080

int main()
{
    int sockfd, newsockfd, portnum, clientlen;
    struct sockaddr_in servaddr, clientaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT_NUMBER);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    while (1)
    {
        // Accept a client connection
        clientlen = sizeof(clientaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);
        if (newsockfd < 0)
        {
            perror("Error accepting client connection");
            continue;
        }

        // Send a welcome message to the client
        write(newsockfd, "Welcome to the port scanner!", 26);

        // Close the client connection
        close(newsockfd);
    }

    return 0;
}