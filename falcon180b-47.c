//Falcon-180B DATASET v1.0 Category: Networking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main()
{
    int sockfd, newsockfd, addrlen, clilen, ret;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket failed");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    ret = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret == -1)
    {
        perror("bind failed");
        exit(1);
    }

    ret = listen(sockfd, BACKLOG);
    if (ret == -1)
    {
        perror("listen failed");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE)
    {
        addrlen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
        if (newsockfd == -1)
        {
            perror("accept failed");
            exit(1);
        }

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (TRUE)
        {
            bzero(buffer, BUF_SIZE);
            ret = recv(newsockfd, buffer, BUF_SIZE, 0);
            if (ret == 0)
            {
                printf("Client disconnected\n");
                break;
            }
            else if (ret == -1)
            {
                perror("recv failed");
                exit(1);
            }

            printf("Received message: %s\n", buffer);

            ret = send(newsockfd, buffer, strlen(buffer), 0);
            if (ret == -1)
            {
                perror("send failed");
                exit(1);
            }
        }

        close(newsockfd);
    }

    return 0;
}