//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 8080
#define MAXLINE 1024

int main(int argc, char **argv) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int addrlen;
    char *message = "Welcome to the server!";
    int n;

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        printf("listen failed\n");
        exit(1);
    }

    addrlen = sizeof(cliaddr);
    while (1) {
        if ((connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &addrlen)) < 0) {
            printf("accept failed\n");
            exit(1);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        send(connfd, message, strlen(message), 0);
        close(connfd);
    }

    return 0;
}