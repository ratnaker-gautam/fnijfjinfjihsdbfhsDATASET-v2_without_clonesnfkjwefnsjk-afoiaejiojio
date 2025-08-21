//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char sendbuf[BUF_SIZE], recvbuf[BUF_SIZE];
    int n;

    if (argc!= 4) {
        printf("Usage: %s <host> <username> <password>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: socket failed\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110);
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        printf("Error: connect failed\n");
        exit(1);
    }

    sprintf(sendbuf, "USER %s\r\n", argv[2]);
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    n = recv(sockfd, recvbuf, BUF_SIZE, 0);
    if (n <= 0) {
        printf("Error: recv failed\n");
        exit(1);
    }

    printf("Server response: %s", recvbuf);

    sprintf(sendbuf, "PASS %s\r\n", argv[3]);
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    n = recv(sockfd, recvbuf, BUF_SIZE, 0);
    if (n <= 0) {
        printf("Error: recv failed\n");
        exit(1);
    }

    printf("Server response: %s", recvbuf);

    close(sockfd);
    return 0;
}