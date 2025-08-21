//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define PORT 8000
#define MAXLINE 1024

int main(int argc, char **argv)
{
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int opt = 1;
    char buffer[MAXLINE];

    if (argc!= 2)
    {
        printf("Usage: %s <IP Address>\n", argv[0]);
        exit(1);
    }

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        printf("Error opening socket\n");
        exit(1);
    }

    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)) < 0)
    {
        printf("Error setting socket option\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listenfd, 5) < 0)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (TRUE)
    {
        printf("Waiting for connection...\n");
        if ((connfd = accept(listenfd, (struct sockaddr *)NULL, NULL)) < 0)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection established with client: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (TRUE)
        {
            memset(buffer, 0, sizeof(buffer));
            if (recv(connfd, buffer, MAXLINE, 0) <= 0)
            {
                printf("Client disconnected\n");
                break;
            }
            printf("Received message: %s\n", buffer);

            if (send(connfd, buffer, strlen(buffer), 0) < 0)
            {
                printf("Error sending message\n");
                break;
            }
        }

        close(connfd);
    }

    close(listenfd);
    return 0;
}