//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define POP3_PORT 110
#define USER "username"
#define PASS "password"
#define SERVER "pop.gmail.com"

int main(int argc, char *argv[]) {
    int sockfd, n;
    char sendline[MAX_LINE], recvline[MAX_LINE];
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, SERVER, &servaddr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address/name\n");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    sprintf(sendline, "USER %s\r\n", USER);
    send(sockfd, sendline, strlen(sendline), 0);

    sprintf(sendline, "PASS %s\r\n", PASS);
    send(sockfd, sendline, strlen(sendline), 0);

    sprintf(sendline, "STAT\r\n");
    send(sockfd, sendline, strlen(sendline), 0);

    n = recv(sockfd, recvline, MAX_LINE, 0);
    if (n <= 0) {
        perror("recv");
        exit(1);
    }

    printf("%s", recvline);

    close(sockfd);

    return 0;
}