//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 21
#define MAXLINE 1000
#define TRUE 1
#define FALSE 0

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char sendline[MAXLINE];
    char recvline[MAXLINE];
    int n;

    if (argc!= 4) {
        printf("Usage: %s <host> <user> <password>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: socket failed\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(struct sockaddr_in));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(struct sockaddr_in)) == -1) {
        printf("Error: connect failed\n");
        exit(1);
    }

    printf("Connected to %s\n", argv[1]);

    sprintf(sendline, "USER %s\r\n", argv[2]);
    send(sockfd, sendline, strlen(sendline), 0);

    recv(sockfd, recvline, MAXLINE, 0);
    printf("Received: %s", recvline);

    sprintf(sendline, "PASS %s\r\n", argv[3]);
    send(sockfd, sendline, strlen(sendline), 0);

    recv(sockfd, recvline, MAXLINE, 0);
    printf("Received: %s", recvline);

    close(sockfd);
    return 0;
}