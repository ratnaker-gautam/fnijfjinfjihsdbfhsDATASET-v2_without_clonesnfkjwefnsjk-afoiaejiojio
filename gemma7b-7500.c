//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen, n;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 10);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive message
    n = read(newsockfd, buffer, 1024);
    if (n < 0)
    {
        perror("Error reading message");
        exit(1);
    }

    // Print message
    printf("Received message: %s", buffer);

    // Send message
    n = write(newsockfd, buffer, n);
    if (n < 0)
    {
        perror("Error sending message");
        exit(1);
    }

    // Close connection
    close(newsockfd);

    return 0;
}