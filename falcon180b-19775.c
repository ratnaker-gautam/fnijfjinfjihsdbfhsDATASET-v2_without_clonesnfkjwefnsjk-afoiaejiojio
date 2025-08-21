//Falcon-180B DATASET v1.0 Category: Networking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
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
    int n;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP_address>\n", argv[0]);
        exit(1);
    }

    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(listenfd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }

    puts("Server is running...");

    while (TRUE) {
        clilen = sizeof(cliaddr);
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s\n", inet_ntoa(cliaddr.sin_addr));

        while (TRUE) {
            bzero(buffer, MAXLINE);
            n = read(connfd, buffer, MAXLINE);
            if (n <= 0) {
                if (n == 0) {
                    printf("Client has disconnected\n");
                } else {
                    perror("read");
                }
                break;
            }

            printf("Received message: %s\n", buffer);

            if (write(connfd, buffer, n) < 0) {
                perror("write");
                exit(1);
            }
        }

        close(connfd);
    }

    return 0;
}