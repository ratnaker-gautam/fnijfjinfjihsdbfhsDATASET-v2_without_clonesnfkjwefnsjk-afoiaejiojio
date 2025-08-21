//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(listenfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        clilen = sizeof(cli_addr);
        connfd = accept(listenfd, (struct sockaddr *)&cli_addr, &clilen);
        if (connfd < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connected by %s\n", inet_ntoa(cli_addr.sin_addr));

        while (1) {
            if (recv(connfd, buffer, sizeof(buffer), 0) < 0) {
                perror("recv");
                exit(1);
            }

            if (send(connfd, buffer, sizeof(buffer), 0) < 0) {
                perror("send");
                exit(1);
            }

            if (strcmp(buffer, "quit") == 0) {
                break;
            }
        }

        close(connfd);
    }

    close(listenfd);
    return 0;
}