//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 5
#define MAXLINE 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void echo(int fd) {
    char buf[MAXLINE];
    while (TRUE) {
        memset(buf, 0, MAXLINE);
        int n = read(fd, buf, MAXLINE);
        if (n <= 0) {
            break;
        }
        write(fd, buf, n);
    }
    close(fd);
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        die("socket failed");
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        die("bind failed");
    }

    if (listen(listenfd, BACKLOG) == -1) {
        die("listen failed");
    }

    while (TRUE) {
        socklen_t clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd == -1) {
            die("accept failed");
        }
        printf("Connection from %s\n", inet_ntoa(cliaddr.sin_addr));
        echo(connfd);
    }

    return 0;
}