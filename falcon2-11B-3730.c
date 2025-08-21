//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 25

int main() {
    int sockfd, numBytes;
    struct sockaddr_in serverAddr;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to SMTP server\n");

    if (send(sockfd, "HELO Alice\r\n", 11, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "MAIL FROM: alice@example.com\r\n", 30, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "RCPT TO: bob@example.com\r\n", 23, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "DATA\r\n", 7, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "Subject: Hello\r\n", 20, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "This is a test message.\r\n.\r\n", 35, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, "QUIT\r\n", 8, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    if (close(sockfd) < 0) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}