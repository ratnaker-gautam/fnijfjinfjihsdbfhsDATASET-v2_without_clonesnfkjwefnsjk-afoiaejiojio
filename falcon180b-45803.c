//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define MAXLINE 8192
#define LISTENQ 1024
#define SERV_PORT 8080
#define TRUE 1
#define FALSE 0
#define SERV_ADDR "127.0.0.1"

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAXLINE];
    int n;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        printf("socket error\n");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(SERV_PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("bind error\n");
        exit(1);
    }

    if (listen(listenfd, LISTENQ) < 0) {
        printf("listen error\n");
        exit(1);
    }

    printf("proxy is running\n");

    while (TRUE) {
        socklen_t clilen;
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0) {
            printf("accept error\n");
            exit(1);
        }

        bzero(buffer, MAXLINE);
        while ((n = read(connfd, buffer, MAXLINE)) > 0) {
            write(connfd, buffer, n);
        }

        close(connfd);
    }

    return 0;
}