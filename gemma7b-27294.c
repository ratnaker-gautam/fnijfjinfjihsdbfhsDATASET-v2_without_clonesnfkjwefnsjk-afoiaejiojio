//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in servaddr, clientaddr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port 8080
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Send welcome message
    write(newsockfd, "Welcome to the C Simple Web Server!", 35);

    // Receive client message
    read(newsockfd, buffer, 1024);

    // Print client message
    printf("Client message: %s\n", buffer);

    // Send response
    write(newsockfd, "Server response: Hello, world!", 30);

    // Close client connection
    close(newsockfd);

    // Close server socket
    close(sockfd);

    return 0;
}