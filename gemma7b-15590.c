//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: puzzling
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define LISTEN_PORT 8080

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Socket error");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(LISTEN_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind error");
        return 1;
    }

    while (1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Accept error");
            continue;
        }

        n = read(newsockfd, buffer, 1024);
        if (n < 0)
        {
            perror("Read error");
            close(newsockfd);
            continue;
        }

        printf("Received message: %s", buffer);

        n = write(newsockfd, buffer, n);
        if (n < 0)
        {
            perror("Write error");
            close(newsockfd);
            continue;
        }

        close(newsockfd);
    }

    return 0;
}