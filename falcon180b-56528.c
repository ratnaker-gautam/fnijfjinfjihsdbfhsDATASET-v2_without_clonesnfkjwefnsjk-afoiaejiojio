//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int listenfd, connfd, addrlen;
    struct sockaddr_in listenaddr, clientaddr;
    char buf[BUF_SIZE];

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <ip_address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1)
        error("socket failed");

    memset(&listenaddr, 0, sizeof(listenaddr));
    listenaddr.sin_family = AF_INET;
    listenaddr.sin_addr.s_addr = inet_addr(argv[1]);
    listenaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&listenaddr, sizeof(listenaddr)) == -1)
        error("bind failed");

    if (listen(listenfd, BACKLOG) == -1)
        error("listen");

    addrlen = sizeof(clientaddr);
    while (TRUE) {
        if ((connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &addrlen)) == -1)
            error("accept");

        printf("Cyberpunk connection from %s on port %d\n", inet_ntoa(clientaddr.sin_addr), ntohs(clientaddr.sin_port));

        while (TRUE) {
            memset(buf, 0, BUF_SIZE);
            if (recv(connfd, buf, BUF_SIZE, 0) <= 0) {
                close(connfd);
                break;
            }
            printf("Received message: %s", buf);

            if (send(connfd, buf, strlen(buf), 0)!= strlen(buf)) {
                close(connfd);
                break;
            }
        }
    }

    close(listenfd);
    return 0;
}