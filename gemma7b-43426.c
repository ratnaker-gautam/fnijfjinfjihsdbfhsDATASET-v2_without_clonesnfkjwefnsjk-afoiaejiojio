//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

int main()
{
    int sockfd, port, n;
    struct sockaddr_in servaddr;
    char buf[1024];

    // Setting up the socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd == -1)
    {
        perror("Error while creating socket");
        exit(1);
    }

    // Binding the socket to a port
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
    {
        perror("Error while binding socket");
        exit(1);
    }

    // Listening for connections
    for (;;)
    {
        // Accepting a connection
        struct sockaddr_in cliaddr;
        int clilen = sizeof(cliaddr);
        int newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);

        // Sending a welcome message
        snprintf(buf, sizeof(buf), "Welcome to the server, %s!", inet_ntoa(cliaddr.sin_addr));
        write(newsockfd, buf, strlen(buf) + 1);

        // Receiving data
        n = read(newsockfd, buf, 1024);
        if (n > 0)
        {
            // Echoing the data back
            write(newsockfd, buf, n);
        }

        // Closing the connection
        close(newsockfd);
    }

    // Closing the socket
    close(sockfd);

    return 0;
}