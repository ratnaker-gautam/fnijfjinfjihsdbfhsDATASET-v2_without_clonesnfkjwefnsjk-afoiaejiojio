//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <time.h>

#define BUF_SIZE 1024
#define POP3_PORT 110
#define USER "username"
#define PASS "password"
#define SERVER "localhost"

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    char buf[BUF_SIZE];
    sprintf(buf, "USER %s\r\n", USER);
    send(sock, buf, strlen(buf), 0);

    char auth[BUF_SIZE];
    sprintf(auth, "AUTH LOGIN\r\n");
    send(sock, auth, strlen(auth), 0);

    char passwd[BUF_SIZE];
    sprintf(passwd, "%s\r\n", PASS);
    send(sock, passwd, strlen(passwd), 0);

    char *response = recv(sock, buf, BUF_SIZE, 0);
    if (response == NULL) {
        perror("recv");
        exit(1);
    }

    printf("Server response: %s\n", response);

    char cmd[BUF_SIZE];
    sprintf(cmd, "STAT\r\n");
    send(sock, cmd, strlen(cmd), 0);

    response = recv(sock, buf, BUF_SIZE, 0);
    if (response == NULL) {
        perror("recv");
        exit(1);
    }

    printf("Server response: %s\n", response);

    close(sock);
    return 0;
}