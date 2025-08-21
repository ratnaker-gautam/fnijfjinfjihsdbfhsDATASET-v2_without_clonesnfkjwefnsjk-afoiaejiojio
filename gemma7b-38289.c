//Gemma-7B DATASET v1.0 Category: Networking ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd, portnum, clilen;
    struct sockaddr_in servaddr, cliaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    printf("Server listening on port %d\n", SERVER_PORT);

    while (1)
    {
        clilen = sizeof(cliaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Client connected from %s:%d\n", inet_ntoa(&cliaddr.sin_addr), htons(cliaddr.sin_port));

        char message[1024];
        recv(newsockfd, message, 1024, 0);
        printf("Received: %s\n", message);

        send(newsockfd, message, strlen(message), 0);
        close(newsockfd);
    }

    return 0;
}