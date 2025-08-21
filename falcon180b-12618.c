//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080
#define BACKLOG 10
#define TRUE 1
#define FALSE 0
#define MAXLINE 1024

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char sendline[MAXLINE], recvline[MAXLINE];
    int n;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        fprintf(stderr, "socket failed\n");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        fprintf(stderr, "bind failed\n");
        exit(1);
    }

    listen(listenfd, BACKLOG);

    while (TRUE) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr));
        if (connfd < 0) {
            fprintf(stderr, "accept failed\n");
            exit(1);
        }
        printf("Connection from %s\n", inet_ntoa(cliaddr.sin_addr));

        bzero(sendline, sizeof(sendline));
        strcpy(sendline, "Welcome to the server\n");
        send(connfd, sendline, strlen(sendline), 0);

        bzero(recvline, sizeof(recvline));
        n = read(connfd, recvline, MAXLINE);
        if (n < 0) {
            fprintf(stderr, "read failed\n");
            exit(1);
        }
        printf("Received message: %s\n", recvline);

        close(connfd);
    }

    return 0;
}