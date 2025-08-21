//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024
#define HOME_PAGE " Claude Shannon Web Server "


int main(int argc, char *argv[])
{
    int sockfd, newsockfd, addrlen;
    int opt = TRUE;
    char buffer[BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int sin_size;
    int err;

    if (argc > 1)
    {
        printf(" Claude Shannon Web Server: Error! ");
        printf("Usage: %s\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf(" Claude Shannon Web Server: Error! ");
        printf("Socket creation failed.\n");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        printf(" Claude Shannon Web Server: Error! ");
        printf("Bind failed.\n");
        exit(1);
    }

    err = listen(sockfd, BACKLOG);

    if (err < 0)
    {
        printf(" Claude Shannon Web Server: Error! ");
        printf("Listen failed.\n");
        exit(1);
    }

    while (opt)
    {
        sin_size = sizeof(cli_addr);

        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&sin_size);

        if (newsockfd < 0)
        {
            printf(" Claude Shannon Web Server: Error! ");
            printf("Accept failed.\n");
            exit(1);
        }

        send(newsockfd, HOME_PAGE, strlen(HOME_PAGE), 0);

        close(newsockfd);
    }

    close(sockfd);
    exit(0);
}