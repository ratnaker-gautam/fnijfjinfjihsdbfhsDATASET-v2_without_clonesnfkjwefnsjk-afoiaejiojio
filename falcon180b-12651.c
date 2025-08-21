//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAXDATASIZE 1024
#define MAXCOMMANDSIZE 512
#define USER "anonymous"
#define PASS "anonymous@"

int main(int argc, char *argv[]) {
    int sockfd, n;
    char sendline[MAXCOMMANDSIZE], recvline[MAXDATASIZE];
    struct sockaddr_in servaddr;
    char *ptr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);

    connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    printf("Connected to FTP server\n");

    send(sockfd, "USER ", 5, 0);
    send(sockfd, USER, strlen(USER), 0);

    recv(sockfd, recvline, MAXDATASIZE, 0);
    printf("FTP server response: %s\n", recvline);

    send(sockfd, "PASS ", 5, 0);
    send(sockfd, PASS, strlen(PASS), 0);

    recv(sockfd, recvline, MAXDATASIZE, 0);
    printf("FTP server response: %s\n", recvline);

    send(sockfd, "LIST ", 5, 0);

    recv(sockfd, recvline, MAXDATASIZE, 0);
    printf("FTP server response: %s\n", recvline);

    close(sockfd);

    return 0;
}