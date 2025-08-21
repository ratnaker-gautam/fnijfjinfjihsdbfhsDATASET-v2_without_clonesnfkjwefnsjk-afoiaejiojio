//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE 1024
#define POP3_PORT 110
#define SMTP_PORT 25
#define USER "username"
#define PASS "password"
#define SERVER "pop.gmail.com"

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char send_buf[MAX_LINE], recv_buf[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    send(sockfd, "USER ", strlen("USER "), 0);
    send(sockfd, USER, strlen(USER), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);

    memset(recv_buf, 0, MAX_LINE);
    recv(sockfd, recv_buf, MAX_LINE, 0);
    printf("Received: %s\n", recv_buf);

    send(sockfd, "PASS ", strlen("PASS "), 0);
    send(sockfd, PASS, strlen(PASS), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);

    memset(recv_buf, 0, MAX_LINE);
    recv(sockfd, recv_buf, MAX_LINE, 0);
    printf("Received: %s\n", recv_buf);

    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);

    memset(recv_buf, 0, MAX_LINE);
    recv(sockfd, recv_buf, MAX_LINE, 0);
    printf("Received: %s\n", recv_buf);

    close(sockfd);

    return 0;
}