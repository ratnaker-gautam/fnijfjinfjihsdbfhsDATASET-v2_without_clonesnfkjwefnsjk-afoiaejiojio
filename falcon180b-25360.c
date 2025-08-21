//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080
#define MAX 100

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;
    socklen_t clilen;
    char buffer[MAX];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);

    if (listenfd == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(listenfd, 5);

    clilen = sizeof(cliaddr);
    puts("Waiting for connection...");

    connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);

    if (connfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    puts("Connection established with client");

    while (1) {
        bzero(buffer, MAX);
        fgets(buffer, MAX, stdin);
        send(connfd, buffer, strlen(buffer), 0);
    }

    close(connfd);
    close(listenfd);

    return 0;
}