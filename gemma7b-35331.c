//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

#define LISTEN_PORT 5000

int main()
{
    int sockfd, newsockfd, port, clientlen;
    struct sockaddr_in serv_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
    if (sockfd < 0)
    {
        perror("Socket error");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(LISTEN_PORT);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Bind error");
        exit(1);
    }

    while (1)
    {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

        if (newsockfd < 0)
        {
            perror("Accept error");
            exit(1);
        }

        char msg[256];
        recv(newsockfd, msg, 256, 0);

        printf("Received message: %s\n", msg);

        send(newsockfd, msg, strlen(msg) + 1, 0);

        close(newsockfd);
    }

    return 0;
}