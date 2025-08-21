//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buffer[1024];

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        error("socket failed");
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        error("bind failed");
    }

    if (listen(listenfd, BACKLOG) < 0) {
        error("listen");
    }

    while (1) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0) {
            error("accept");
        }

        printf("Connection from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            ssize_t bytes_received = recv(connfd, buffer, sizeof(buffer), 0);

            if (bytes_received <= 0) {
                close(connfd);
                printf("Connection closed\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            ssize_t bytes_sent = send(connfd, buffer, strlen(buffer), 0);

            if (bytes_sent <= 0) {
                close(connfd);
                printf("Connection closed\n");
                break;
            }
        }
    }

    close(listenfd);

    return 0;
}