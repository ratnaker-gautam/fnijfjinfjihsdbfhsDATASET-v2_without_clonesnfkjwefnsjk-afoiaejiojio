//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];
    int n;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    if (listenfd == 0) {
        printf("socket failed\n");
        exit(0);
    }

    memset(&servaddr, 0, sizeof(servaddr));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    listen(listenfd, 5);

    while (1) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &n);

        if (connfd < 0) {
            printf("accept failed\n");
            exit(0);
        }

        printf("connected with : %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (1) {
            bzero(buffer, 1024);

            n = read(connfd, buffer, 1024);

            if (n <= 0) {
                printf("client close connection\n");
                close(connfd);
                break;
            }

            buffer[n] = '\0';

            printf("recv string : %s\n", buffer);

            send(connfd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}