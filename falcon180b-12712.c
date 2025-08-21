//Falcon-180B DATASET v1.0 Category: Chat server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888
#define BACKLOG 10

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buffer[1024];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(listenfd, BACKLOG);

    while (TRUE) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(connfd, "Welcome to the chat server!\n", strlen("Welcome to the chat server!\n"), 0);

        while (TRUE) {
            bzero(buffer, 1024);
            memset(buffer, 0, 1024);
            recv(connfd, buffer, 1024, 0);

            if (strcmp(buffer, "quit") == 0) {
                send(connfd, "Bye! ", strlen("Bye! "), 0);
                break;
            }

            send(connfd, buffer, strlen(buffer), 0);
        }

        close(connfd);
    }

    close(listenfd);
    return 0;
}