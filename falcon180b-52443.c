//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>

#define POP3_SERVER "pop3.example.com"
#define POP3_PORT 110
#define USER "username"
#define PASS "password"
#define DELIMITER "\r\n"

#define MAX_COMMAND_LEN 1024
#define MAX_RESPONSE_LEN 10240

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[MAX_COMMAND_LEN];
    char recv_buffer[MAX_RESPONSE_LEN];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(POP3_SERVER);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    memset(send_buffer, 0, MAX_COMMAND_LEN);
    sprintf(send_buffer, "USER %s%s", USER, DELIMITER);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    memset(recv_buffer, 0, MAX_RESPONSE_LEN);
    n = recv(sockfd, recv_buffer, MAX_RESPONSE_LEN, 0);
    if (n <= 0) {
        perror("recv");
        exit(1);
    }

    printf("Server response: %s", recv_buffer);

    memset(send_buffer, 0, MAX_COMMAND_LEN);
    sprintf(send_buffer, "PASS %s%s", PASS, DELIMITER);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    memset(recv_buffer, 0, MAX_RESPONSE_LEN);
    n = recv(sockfd, recv_buffer, MAX_RESPONSE_LEN, 0);
    if (n <= 0) {
        perror("recv");
        exit(1);
    }

    printf("Server response: %s", recv_buffer);

    memset(send_buffer, 0, MAX_COMMAND_LEN);
    sprintf(send_buffer, "STAT%s", DELIMITER);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    memset(recv_buffer, 0, MAX_RESPONSE_LEN);
    n = recv(sockfd, recv_buffer, MAX_RESPONSE_LEN, 0);
    if (n <= 0) {
        perror("recv");
        exit(1);
    }

    printf("Server response: %s", recv_buffer);

    close(sockfd);
    return 0;
}