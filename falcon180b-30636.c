//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define PORT 8080
#define BACKLOG 10
#define MAXLINE 1024

int main(int argc, char **argv) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAXLINE];
    socklen_t addrlen;
    struct timeval tv;

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <ip_address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr.s_addr);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        addrlen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &addrlen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (1) {
            memset(buffer, 0, MAXLINE);
            if (recv(connfd, buffer, MAXLINE, 0) == 0) {
                printf("Client disconnected\n");
                close(connfd);
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0) {
                printf("Closing connection\n");
                close(connfd);
                break;
            }

            tv.tv_sec = 0;
            tv.tv_usec = 100000; // 100 milliseconds
            setsockopt(connfd, SOL_SOCKET, SO_RCVTIMEO, (char *)&tv, sizeof(tv));

            if (send(connfd, buffer, strlen(buffer), 0) == -1) {
                perror("send");
                close(connfd);
                break;
            }
        }
    }

    close(listenfd);
    return 0;
}