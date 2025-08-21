//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    int n;
    int port = 25;

    if (argc!= 4) {
        printf("Usage:./client <server_address> <username> <password>\n");
        exit(1);
    }

    strcpy(server_addr.sin_zero, "");
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    printf("Connecting to %s:%d\n", argv[1], port);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("Connected\n");

    sprintf(buffer, "EHLO %s\r\n", argv[1]);
    send(sockfd, buffer, strlen(buffer), 0);

    n = recv(sockfd, buffer, BUF_SIZE, 0);

    if (n < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received: %s", buffer);

    sprintf(buffer, "AUTH LOGIN\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    n = recv(sockfd, buffer, BUF_SIZE, 0);

    if (n < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received: %s", buffer);

    sprintf(buffer, "%s\r\n", argv[2]);
    send(sockfd, buffer, strlen(buffer), 0);

    n = recv(sockfd, buffer, BUF_SIZE, 0);

    if (n < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received: %s", buffer);

    sprintf(buffer, "%s\r\n", argv[3]);
    send(sockfd, buffer, strlen(buffer), 0);

    n = recv(sockfd, buffer, BUF_SIZE, 0);

    if (n < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received: %s", buffer);

    close(sockfd);

    return 0;
}