//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, ret;
    struct sockaddr_in servaddr;
    char *ip;
    char buf[BUF_SIZE];

    if (argc!= 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    ip = argv[1];
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(7);
    if (inet_pton(AF_INET, ip, &servaddr.sin_addr) <= 0) {
        printf("Invalid IP address\n");
        exit(1);
    }

    ret = connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (ret == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to %s\n", ip);

    while (1) {
        memset(buf, 0, BUF_SIZE);
        ret = recv(sockfd, buf, BUF_SIZE, 0);
        if (ret <= 0) {
            printf("Disconnected\n");
            break;
        }
        printf("%s", buf);
    }

    close(sockfd);
    return 0;
}