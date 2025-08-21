//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(SERVER_PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        perror("Error binding socket");
        return 1;
    }

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        printf("Client connected from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        memset(buffer, 0, 1024);
        recv(newsockfd, buffer, 1024, 0);

        printf("Client message: %s\n", buffer);

        memset(buffer, 0, 1024);
        sprintf(buffer, "Server message: Hello, %s!", buffer);

        send(newsockfd, buffer, strlen(buffer), 0);

        close(newsockfd);
    }

    return 0;
}