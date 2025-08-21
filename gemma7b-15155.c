//Gemma-7B DATASET v1.0 Category: Chat server ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#define BUFFER_SIZE 4096

int main()
{
    int sockfd, newsockfd, clientlen;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in servaddr, cliaddr;
    int i, n, port = 8888;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind to port
    servaddr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    clientlen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Communication loop
    while (1)
    {
        // Receive message
        n = read(newsockfd, buffer, BUFFER_SIZE);
        if (n < 0)
        {
            perror("Error receiving message");
            break;
        }

        // Print message
        printf("Client: %s\n", buffer);

        // Send message
        n = write(newsockfd, buffer, n);
        if (n < 0)
        {
            perror("Error sending message");
            break;
        }

        // Check for end-of-conversation
        if (strcmp(buffer, "quit") == 0)
        {
            break;
        }
    }

    // Close connections
    close(newsockfd);
    close(sockfd);

    return 0;
}