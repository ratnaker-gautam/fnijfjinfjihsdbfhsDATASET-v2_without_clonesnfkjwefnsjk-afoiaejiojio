//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: visionary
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
#define MAXLINE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAXLINE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        error_handling("socket failed");
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(listenfd, BACKLOG) == -1) {
        error_handling("listen");
    }

    while (1) {
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr));
        if (connfd == -1) {
            error_handling("accept");
        }
        printf("Connection from %s\n", inet_ntoa(cliaddr.sin_addr));

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(connfd, buffer, MAXLINE, 0) <= 0) {
                error_handling("recv");
                break;
            }
            printf("Received message: %s\n", buffer);

            if (send(connfd, buffer, strlen(buffer), 0) <= 0) {
                error_handling("send");
                break;
            }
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