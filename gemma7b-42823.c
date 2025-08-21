//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

void handle_client(int sockfd)
{
    char buff[1024];
    int nread = read(sockfd, buff, 1024);
    if (nread > 0)
    {
        printf("Client: %s\n", buff);
        write(sockfd, buff, nread);
    }
    close(sockfd);
}

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    char msg[] = "Hello, world!";

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Handle clients
    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        handle_client(newsockfd);
    }

    close(sockfd);
    return 0;
}