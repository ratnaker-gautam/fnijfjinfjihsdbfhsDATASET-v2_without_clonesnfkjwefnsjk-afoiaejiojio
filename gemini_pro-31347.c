//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 4096

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;
    char recvline[MAXLINE];
    char sendline[MAXLINE];

    if (argc != 2) {
        fprintf(stderr, "usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(2);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(3);
    }

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(4);
    }

    sprintf(sendline, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", argv[1]);
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        perror("send");
        exit(5);
    }

    while (1) {
        if (recv(sockfd, recvline, MAXLINE, 0) <= 0) {
            break;
        }
        printf("%s", recvline);
    }

    close(sockfd);
    return 0;
}