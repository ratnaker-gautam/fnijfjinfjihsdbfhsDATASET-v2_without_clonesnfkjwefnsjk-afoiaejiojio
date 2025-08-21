//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define SERVER "localhost"
#define PORT 110
#define USER "username"
#define PASS "password"

#define BUF_SIZE 1024

void die(const char* msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        die("socket failed");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        die("connect failed");
    }

    printf("Connected to %s:%d\n", SERVER, PORT);

    strcpy(send_buf, "USER ");
    strcat(send_buf, USER);
    strcat(send_buf, "\r\n");
    send(sock, send_buf, strlen(send_buf), 0);

    strcpy(send_buf, "PASS ");
    strcat(send_buf, PASS);
    strcat(send_buf, "\r\n");
    send(sock, send_buf, strlen(send_buf), 0);

    while (1) {
        memset(recv_buf, 0, BUF_SIZE);
        n = recv(sock, recv_buf, BUF_SIZE, 0);
        if (n <= 0) {
            break;
        }

        printf("%s", recv_buf);
    }

    close(sock);
    return 0;
}