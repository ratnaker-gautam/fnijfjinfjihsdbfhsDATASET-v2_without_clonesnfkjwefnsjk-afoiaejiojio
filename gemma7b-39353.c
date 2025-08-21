//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in servaddr, clientaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    clientlen = sizeof(clientaddr);

    newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen);

    if (newsockfd < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    char buffer[1024];

    recv(newsockfd, buffer, 1024, 0);

    printf("Client: %s\n", buffer);

    send(newsockfd, buffer, 1024, 0);

    close(newsockfd);

    return 0;
}