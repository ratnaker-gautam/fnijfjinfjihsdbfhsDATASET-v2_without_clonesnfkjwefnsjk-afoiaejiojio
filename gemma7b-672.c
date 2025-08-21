//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, portno, clilen;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in servaddr, cliaddr;

    // Define the port number
    portno = 5000;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Bind the socket to a port
    servaddr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, &clilen);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        return 1;
    }

    // Send a message to the client
    sprintf(buffer, "Hello, client!");
    write(newsockfd, buffer, BUFFER_SIZE);

    // Receive a message from the client
    read(newsockfd, buffer, BUFFER_SIZE);
    printf("Client: %s\n", buffer);

    // Close the client connection
    close(newsockfd);

    // Close the socket
    close(sockfd);

    return 0;
}