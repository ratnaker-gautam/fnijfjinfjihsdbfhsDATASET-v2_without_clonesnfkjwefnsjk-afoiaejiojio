//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <time.h>

#define MAX 1000
#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    SA clientaddr;
    socklen_t clientlen;
    char buffer[MAX];
    int ret;
    struct sockaddr_in serveraddr;

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <ip_address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr(argv[1]);
    serveraddr.sin_port = htons(PORT);

    ret = bind(listenfd, (SA *)&serveraddr, sizeof(serveraddr));
    if (ret == -1) {
        perror("bind");
        exit(1);
    }

    ret = listen(listenfd, 10);
    if (ret == -1) {
        perror("listen");
        exit(1);
    }

    printf("Romeo is listening on port %d...\n", PORT);

    while (1) {
        clientlen = sizeof(clientaddr);
        connfd = accept(listenfd, (SA *)&clientaddr, &clientlen);
        if (connfd == -1) {
            perror("accept");
            exit(1);
        }

        printf("Juliet connected.\n");

        while (1) {
            memset(buffer, 0, MAX);
            ret = read(connfd, buffer, MAX);
            if (ret <= 0) {
                if (ret == 0) {
                    printf("Juliet left.\n");
                } else {
                    perror("read");
                }
                break;
            }

            buffer[ret] = '\0';
            printf("Juliet: %s\n", buffer);

            ret = write(connfd, buffer, strlen(buffer));
            if (ret <= 0) {
                if (ret == 0) {
                    printf("Romeo left.\n");
                } else {
                    perror("write");
                }
                break;
            }
        }

        close(connfd);
    }

    close(listenfd);

    return 0;
}