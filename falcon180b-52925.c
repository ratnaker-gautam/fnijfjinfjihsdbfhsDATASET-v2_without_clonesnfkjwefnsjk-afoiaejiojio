//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>

#define PORT 21
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendbuf[BUF_SIZE];
    char recvbuf[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    while (1) {
        memset(sendbuf, 0, BUF_SIZE);
        memset(recvbuf, 0, BUF_SIZE);

        printf("Enter command: ");
        fgets(sendbuf, BUF_SIZE, stdin);

        if (send(sockfd, sendbuf, strlen(sendbuf), 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        n = recv(sockfd, recvbuf, BUF_SIZE, 0);
        if (n < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Server response: %s\n", recvbuf);
    }

    close(sockfd);
    return 0;
}