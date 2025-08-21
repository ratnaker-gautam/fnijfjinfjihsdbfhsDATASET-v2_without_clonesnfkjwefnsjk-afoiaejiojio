//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: intelligent
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char sendbuf[100];
    char recvbuf[100];

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(80);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address: %s\n", argv[1]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("Connected to %s\n", argv[1]);

    while (1) {
        bzero(sendbuf, 100);
        sprintf(sendbuf, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", argv[1]);
        if (send(sockfd, sendbuf, strlen(sendbuf), 0) < 0) {
            perror("send");
            exit(1);
        }

        bzero(recvbuf, 100);
        n = recv(sockfd, recvbuf, 100, 0);
        if (n <= 0) {
            perror("recv");
            exit(1);
        }

        printf("%s\n", recvbuf);
    }

    return 0;
}