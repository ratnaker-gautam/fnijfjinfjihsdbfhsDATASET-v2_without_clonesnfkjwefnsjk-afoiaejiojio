//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: optimized
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen, n;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    // Listen for clients
    listen(sockfd, &clientlen);

    // Accept a client
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client");
        return 1;
    }

    // Receive data from client
    n = read(newsockfd, buffer, 1024);
    if (n < 0)
    {
        perror("Error receiving data");
        return 1;
    }

    // Send data to client
    n = write(newsockfd, buffer, n);
    if (n < 0)
    {
        perror("Error sending data");
        return 1;
    }

    // Close client connection
    close(newsockfd);

    return 0;
}