//Gemma-7B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int sockfd, newsockfd, portno = 8080, clilen, flag = 0;
    char buffer[1024], msg[1024], hostname[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Binding to port
    bind(sockfd, (struct sockaddr *)NULL, 0);

    // Listening for clients
    while (1)
    {
        // Accept client connection
        newsockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        // Get client hostname
        gethostname(hostname, sizeof(hostname));

        // Send welcome message
        sprintf(msg, "Welcome to the server, %s!", hostname);
        send(newsockfd, msg, strlen(msg), 0);

        // Receive client message
        recv(newsockfd, buffer, 1024, 0);

        // Check if client wants to quit
        if (strcmp(buffer, "quit") == 0)
        {
            flag = 1;
            break;
        }

        // Echo client message back
        send(newsockfd, buffer, strlen(buffer), 0);

        // Close client connection
        close(newsockfd);
    }

    // Quit if flag is set
    if (flag)
    {
        close(sockfd);
        exit(0);
    }

    return 0;
}