//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8888

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Socket error");
        return 1;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
        if (newsockfd < 0)
        {
            perror("Accept error");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        memset(buffer, 0, 1024);
        read(newsockfd, buffer, 1024);
        printf("Received: %s\n", buffer);

        memset(buffer, 0, 1024);
        strcpy(buffer, "Hello, client!");
        write(newsockfd, buffer, strlen(buffer) + 1);

        close(newsockfd);
    }

    return 0;
}