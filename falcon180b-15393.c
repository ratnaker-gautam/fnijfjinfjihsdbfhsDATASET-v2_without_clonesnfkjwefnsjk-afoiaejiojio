//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char sendline[MAXLINE], recvline[MAXLINE];
    int n;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    puts("Server is waiting for love connection...");

    while (TRUE) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr));
        if (connfd == -1) {
            perror("accept");
            exit(1);
        }

        puts("New love connection established!");

        while (TRUE) {
            bzero(sendline, sizeof(sendline));
            bzero(recvline, sizeof(recvline));

            if (send(connfd, "I love you! ", strlen("I love you! "), 0) == -1) {
                perror("send");
                exit(1);
            }

            n = read(connfd, recvline, MAXLINE);
            if (n == 0) {
                puts("Love has ended...");
                break;
            }

            recvline[n] = '\0';
            printf("Love message received: %s\n", recvline);

            if (strcasecmp(recvline, "I love you too! ") == 0) {
                puts("True love found! ");
                break;
            }
        }

        close(connfd);
    }

    close(listenfd);
    return 0;
}