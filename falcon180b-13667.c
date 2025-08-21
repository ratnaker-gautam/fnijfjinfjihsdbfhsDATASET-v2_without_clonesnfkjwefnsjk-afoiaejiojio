//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8888
#define BACKLOG 10
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAXLINE];
    int n;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE) {
        if ((connfd = accept(listenfd, (struct sockaddr *)&cliaddr, sizeof(cliaddr))) == -1) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s on port %d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while ((n = read(connfd, buffer, MAXLINE)) > 0) {
            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);
        }

        close(connfd);
    }

    return 0;
}