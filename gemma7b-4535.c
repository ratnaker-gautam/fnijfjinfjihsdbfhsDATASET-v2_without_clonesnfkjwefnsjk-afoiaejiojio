//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        memset(buffer, 0, 1024);
        read(newsockfd, buffer, 1024);
        printf("Received: %s\n", buffer);

        write(newsockfd, buffer, strlen(buffer) + 1);
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}