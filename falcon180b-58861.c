//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <sys/wait.h>

#define BUFSIZE 1024
#define PORT 8080
#define WHITELIST "127.0.0.1"

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buf[BUFSIZE];
    int addrlen = sizeof(cliaddr);

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &addrlen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        if (inet_ntop(AF_INET, &cliaddr.sin_addr, buf, BUFSIZE) == NULL) {
            strcpy(buf, "unknown");
        }

        printf("Connection from %s:%d\n", buf, ntohs(cliaddr.sin_port));

        if (strcmp(buf, WHITELIST)!= 0) {
            close(connfd);
            continue;
        }

        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            exit(1);
        } else if (pid == 0) {
            close(listenfd);
            dup2(connfd, 0);
            dup2(connfd, 1);
            dup2(connfd, 2);
            close(connfd);

            execlp("/usr/bin/netcat", "netcat", NULL);
            perror("execlp");
            exit(1);
        } else {
            close(connfd);
            waitpid(pid, NULL, 0);
        }
    }

    return 0;
}