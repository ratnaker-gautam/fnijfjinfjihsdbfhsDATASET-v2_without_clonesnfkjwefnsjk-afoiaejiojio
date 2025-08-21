//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buff[MAXLINE];
    int n;

    if (argc!= 2) {
        printf("usage: %s <ip address>\n", argv[0]);
        exit(0);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        printf("socket failed\n");
        exit(0);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        printf("bind failed\n");
        exit(0);
    }

    listen(listenfd, BACKLOG);
    printf("server is listening on port %d\n", PORT);

    while (TRUE) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr));
        if (connfd == -1) {
            printf("accept failed\n");
            exit(0);
        }

        printf("client connected: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (TRUE) {
            bzero(buff, MAXLINE);
            n = recv(connfd, buff, MAXLINE, 0);
            if (n <= 0) {
                printf("client disconnected\n");
                close(connfd);
                break;
            }

            printf("client message: %s\n", buff);

            if (strcmp(buff, "bye") == 0) {
                send(connfd, "server bye", strlen("server bye"), 0);
                close(connfd);
                break;
            }

            send(connfd, "server echo", strlen("server echo"), 0);
        }
    }

    return 0;
}