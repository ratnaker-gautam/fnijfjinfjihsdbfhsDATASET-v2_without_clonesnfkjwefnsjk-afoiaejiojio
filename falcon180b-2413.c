//Falcon-180B DATASET v1.0 Category: System administration ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

#define TRUE 1
#define FALSE 0
#define MAX 256
#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[])
{
    int opt = TRUE;
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int addrlen = sizeof(cliaddr);
    char buffer[MAX];
    pid_t pid;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket failed");
        exit(1);
    }

    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(listenfd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    while (TRUE) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &addrlen);
        if (connfd < 0) {
            perror("accept");
            exit(1);
        }

        pid = fork();
        if (pid < 0) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            close(listenfd);
            dup2(connfd, 0);
            dup2(connfd, 1);
            dup2(connfd, 2);
            close(connfd);
            execlp("bash", "bash", NULL);
            perror("execlp");
            exit(1);
        } else {
            close(connfd);
        }
    }

    return 0;
}