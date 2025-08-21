//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MAXLINE 4096
#define TRUE 1
#define FALSE 0
#define PORT 8080

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    int opt = TRUE;
    int addrlen = sizeof(cliaddr);

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <ip_address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        error_handling("socket failed");
    }

    setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listenfd, 5) < 0) {
        error_handling("listen");
    }

    while (TRUE) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &addrlen);
        if (connfd < 0) {
            error_handling("accept");
        }

        printf("Connection from: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        char buffer[MAXLINE];
        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));
            int bytes_received = recv(connfd, buffer, sizeof(buffer), 0);

            if (bytes_received <= 0) {
                break;
            }

            printf("Received message: %s\n", buffer);

            send(connfd, buffer, strlen(buffer), 0);
        }

        close(connfd);
    }

    close(listenfd);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}