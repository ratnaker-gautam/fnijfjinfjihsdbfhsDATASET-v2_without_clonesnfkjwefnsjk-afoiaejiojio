//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: invasive
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int sockfd, newsockfd, clientlen, i;
    struct sockaddr_in serv_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    listen(sockfd, 5);

    while (1)
    {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));

        for (i = 0; i < 10; i++)
        {
            char buff[1024];
            memset(buff, 0, 1024);

            printf("Sending ping...\n");
            send(newsockfd, "PING", 5, 0);

            printf("Waiting for reply...\n");
            recv(newsockfd, buff, 1024, 0);

            printf("Reply received: %s\n", buff);
        }

        close(newsockfd);
    }

    return 0;
}