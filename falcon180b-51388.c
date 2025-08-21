//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>

#define POP3_PORT 110
#define BUF_SIZE 1024

#define POP3_USER "username"
#define POP3_PASS "password"

void pop3_send(int sock, char *buf)
{
    send(sock, buf, strlen(buf), 0);
}

char *pop3_recv(int sock)
{
    char buf[BUF_SIZE];
    int len = 0;
    char *ret = NULL;
    while (1) {
        memset(buf, 0, BUF_SIZE);
        len = recv(sock, buf, BUF_SIZE, 0);
        if (len <= 0) {
            break;
        }
        buf[len] = '\0';
        ret = strstr(buf, "\r\n");
        if (ret!= NULL) {
            break;
        }
    }
    return ret + 2;
}

int pop3_login(int sock)
{
    char buf[BUF_SIZE];
    pop3_send(sock, "USER " POP3_USER);
    pop3_recv(sock);
    pop3_send(sock, "PASS " POP3_PASS);
    pop3_recv(sock);
    return 0;
}

int main()
{
    int sock;
    struct sockaddr_in server;
    char buf[BUF_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    pop3_login(sock);

    while (1) {
        memset(buf, 0, BUF_SIZE);
        pop3_recv(sock);
        printf("%s", buf);
    }

    close(sock);
    return 0;
}