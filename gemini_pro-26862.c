//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: automated
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024

int main(int argc, char **argv) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char sendline[BUFSIZE], recvline[BUFSIZE];
    char *host, *user, *pass;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <host> <user> <pass>\n", argv[0]);
        exit(1);
    }

    host = argv[1];
    user = argv[2];
    pass = argv[3];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110);
    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton error for %s\n", host);
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    n = recv(sockfd, recvline, BUFSIZE, 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    printf("%s\n", recvline);

    snprintf(sendline, BUFSIZE, "USER %s\r\n", user);
    n = send(sockfd, sendline, strlen(sendline), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, recvline, BUFSIZE, 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    printf("%s\n", recvline);

    snprintf(sendline, BUFSIZE, "PASS %s\r\n", pass);
    n = send(sockfd, sendline, strlen(sendline), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, recvline, BUFSIZE, 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    printf("%s\n", recvline);

    snprintf(sendline, BUFSIZE, "STAT\r\n");
    n = send(sockfd, sendline, strlen(sendline), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    n = recv(sockfd, recvline, BUFSIZE, 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    printf("%s\n", recvline);

    snprintf(sendline, BUFSIZE, "LIST\r\n");
    n = send(sockfd, sendline, strlen(sendline), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    while ((n = recv(sockfd, recvline, BUFSIZE, 0)) > 0) {
        printf("%s\n", recvline);
    }

    if (n == -1) {
        perror("recv");
        exit(1);
    }

    snprintf(sendline, BUFSIZE, "QUIT\r\n");
    n = send(sockfd, sendline, strlen(sendline), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    close(sockfd);
    return 0;
}