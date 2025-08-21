//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024
#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASS "password"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    bool login = false;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "localhost", &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    send(sockfd, "USER ", strlen("USER "), 0);
    recv(sockfd, recv_buf, BUF_SIZE, 0);
    if (strcmp(recv_buf, "+OK") == 0) {
        send(sockfd, POP3_USER, strlen(POP3_USER), 0);
        recv(sockfd, recv_buf, BUF_SIZE, 0);
        if (strcmp(recv_buf, "+OK") == 0) {
            send(sockfd, "PASS ", strlen("PASS "), 0);
            send(sockfd, POP3_PASS, strlen(POP3_PASS), 0);
            recv(sockfd, recv_buf, BUF_SIZE, 0);
            if (strcmp(recv_buf, "+OK") == 0) {
                login = true;
            }
        }
    }

    while (login) {
        printf("Enter command: ");
        fgets(send_buf, BUF_SIZE, stdin);
        send(sockfd, send_buf, strlen(send_buf), 0);
        recv(sockfd, recv_buf, BUF_SIZE, 0);
        printf("%s\n", recv_buf);

        if (strcmp(recv_buf, ".") == 0) {
            login = false;
        }
    }

    close(sockfd);
    return 0;
}