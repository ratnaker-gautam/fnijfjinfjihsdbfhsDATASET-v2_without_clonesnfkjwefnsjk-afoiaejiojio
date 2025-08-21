//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASSWORD "password"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendline[MAX_LINE_LENGTH];
    char recvline[MAX_LINE_LENGTH];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    serv_addr.sin_addr.s_addr = inet_addr("pop3.example.com");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to POP3 server\n");

    send(sockfd, "USER ", strlen("USER "), 0);
    send(sockfd, POP3_USER, strlen(POP3_USER), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);

    recv(sockfd, recvline, MAX_LINE_LENGTH, 0);
    printf("POP3 server response: %s", recvline);

    send(sockfd, "PASS ", strlen("PASS "), 0);
    send(sockfd, POP3_PASSWORD, strlen(POP3_PASSWORD), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);

    recv(sockfd, recvline, MAX_LINE_LENGTH, 0);
    printf("POP3 server response: %s", recvline);

    send(sockfd, "STAT\r\n", strlen("STAT\r\n"), 0);

    recv(sockfd, recvline, MAX_LINE_LENGTH, 0);
    printf("POP3 server response: %s", recvline);

    close(sockfd);

    return 0;
}