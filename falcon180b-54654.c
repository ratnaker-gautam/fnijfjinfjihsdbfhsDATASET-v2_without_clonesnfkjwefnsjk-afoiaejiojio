//Falcon-180B DATASET v1.0 Category: Networking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 10
#define MAXLINE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAXLINE];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        die("socket failed");
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        die("bind failed");
    }

    if (listen(listenfd, BACKLOG) == -1) {
        die("listen failed");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        socklen_t clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd == -1) {
            die("accept failed");
        }

        printf("Connection from %s\n", inet_ntoa(cliaddr.sin_addr));

        while (1) {
            memset(buffer, 0, MAXLINE);
            int n = read(connfd, buffer, MAXLINE);
            if (n <= 0) {
                break;
            }

            write(connfd, buffer, n);
        }

        close(connfd);
    }

    return 0;
}