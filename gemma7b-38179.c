//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

#define PORT_SCAN_SIZE 10

int main()
{
    int sockfd, newsockfd, port, i, scansize = PORT_SCAN_SIZE;
    char buffer[1024];
    struct sockaddr_in servaddr, cliaddr;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Binding the socket
    servaddr.sin_port = htons(8080);
    servaddr.sin_family = AF_INET;
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listening for clients
    listen(sockfd, 5);

    // Scanning ports
    for (i = 0; i < scansize; i++)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Sending a message
        sprintf(buffer, "Hello, world from port %d!", i);
        write(newsockfd, buffer, strlen(buffer));

        // Closing the connection
        close(newsockfd);
    }

    return 0;
}