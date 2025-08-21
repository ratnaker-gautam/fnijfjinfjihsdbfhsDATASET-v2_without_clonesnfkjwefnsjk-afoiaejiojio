//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in servaddr, cliaddr;

    // Bind socket to port
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, &clientlen);

    // Accept connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send welcome message
    char message[] = "Welcome to the C Simple Web Server!";
    write(newsockfd, message, sizeof(message));

    // Receive data
    char buffer[1024];
    int bytesRead = read(newsockfd, buffer, 1024);
    if (bytesRead < 0)
    {
        perror("Error reading data");
        exit(1);
    }

    // Print data
    printf("Received data: %s", buffer);

    // Close connection
    close(newsockfd);

    return 0;
}