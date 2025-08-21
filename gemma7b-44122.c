//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, port;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Binding to port
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listening for connections
    listen(sockfd, 10);

    // Handling connections
    while (1)
    {
        // Accepting connection
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Receiving message
        memset(buffer, 0, 1024);
        recv(newsockfd, buffer, 1024, 0);

        // Sending message
        printf("Client: %s\n", buffer);
        send(newsockfd, buffer, strlen(buffer) + 1, 0);

        // Closing connection
        close(newsockfd);
    }

    return 0;
}