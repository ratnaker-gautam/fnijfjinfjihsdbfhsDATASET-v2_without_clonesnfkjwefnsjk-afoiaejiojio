//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT "8080"
#define BACKLOG 10
#define MAXLINE 1024

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buf[MAXLINE];

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <IP_address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1)
        error("socket failed");

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(atoi(PORT));
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
        error("bind failed");

    if (listen(listenfd, BACKLOG) == -1)
        error("listen");

    while (1) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd == -1)
            error("accept");

        printf("connected with %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (1) {
            bzero(buf, MAXLINE);
            if (recv(connfd, buf, MAXLINE, 0) == -1)
                error("recv");

            if (strncmp(buf, "bye", 3) == 0) {
                printf("client %s:%d closed\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));
                break;
            }

            printf("message from client: %s\n", buf);
        }

        close(connfd);
    }

    return 0;
}