//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define HTTP_PORT 80

int main(int argc, char *argv[]) {
    char *host, *path;
    int sockfd;
    struct sockaddr_in servaddr;
    char recvline[4096];

    if (argc != 3) {
        fprintf(stderr, "usage: %s host path\n", argv[0]);
        exit(1);
    }

    host = argv[1];
    path = argv[2];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(HTTP_PORT);
    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton error for %s\n", host);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    char request[4096];
    sprintf(request, "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", path, host);
    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("send");
        exit(1);
    }

    int n;
    while ((n = recv(sockfd, recvline, 4096, 0)) > 0) {
        if (write(STDOUT_FILENO, recvline, n) < 0) {
            perror("write");
            exit(1);
        }
    }

    if (n < 0) {
        perror("recv");
        exit(1);
    }

    close(sockfd);
    return 0;
}