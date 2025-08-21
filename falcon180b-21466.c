//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;
    socklen_t clilen;
    char buffer[MAXLINE];

    if (argc!= 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        exit(0);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        printf("Error opening socket.\n");
        exit(0);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error binding.\n");
        exit(0);
    }

    if (listen(listenfd, BACKLOG) < 0) {
        printf("Error listening.\n");
        exit(0);
    }

    while (TRUE) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0) {
            printf("Error accepting.\n");
            continue;
        }

        printf("Connection from %s on port %d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (TRUE) {
            bzero(buffer, MAXLINE);
            if (recv(connfd, buffer, MAXLINE, 0) <= 0) {
                printf("Connection closed by client.\n");
                break;
            }

            printf("Received message: %s", buffer);

            if (send(connfd, buffer, strlen(buffer), 0) < 0) {
                printf("Error sending message.\n");
                break;
            }
        }

        close(connfd);
    }

    return 0;
}