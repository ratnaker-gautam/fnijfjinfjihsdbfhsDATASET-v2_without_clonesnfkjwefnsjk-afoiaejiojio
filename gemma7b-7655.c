//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, portno = 8080, clilen;
    char buffer[1024];
    struct sockaddr_in serv_addr, cli_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, 5);

    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Receive data from the client
    memset(buffer, 0, 1024);
    recv(newsockfd, buffer, 1024, 0);

    // Print the data received from the client
    printf("Client: %s\n", buffer);

    // Send data to the client
    sprintf(buffer, "Hello, %s!", buffer);
    send(newsockfd, buffer, strlen(buffer) + 1, 0);

    // Close the client connection
    close(newsockfd);

    return 0;
}