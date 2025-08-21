//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE 1024
#define POP3_PORT 110
#define USER "your_username"
#define PASS "your_password"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char sendline[MAX_LINE], recvline[MAX_LINE];
    char *p;
    char username[50] = USER;
    char password[50] = PASS;
    char response[MAX_LINE];
    int state = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("socket failed\n");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        printf("connect failed\n");
        exit(1);
    }

    printf("connected\n");

    while (1) {
        memset(sendline, 0, MAX_LINE);
        memset(recvline, 0, MAX_LINE);
        printf("Enter command: ");
        fgets(sendline, MAX_LINE, stdin);
        send(sockfd, sendline, strlen(sendline), 0);
        if (recv(sockfd, recvline, MAX_LINE, 0) <= 0) {
            printf("disconnected\n");
            exit(1);
        }
        printf("Received: %s\n", recvline);
        p = strtok(recvline, "\r\n");
        while (p!= NULL) {
            if (state == 0) {
                if (strncasecmp(p, "+OK", 3) == 0) {
                    state = 1;
                }
            } else if (state == 1) {
                if (strncasecmp(p, "+OK", 3) == 0) {
                    state = 2;
                } else if (strncasecmp(p, "-ERR", 4) == 0) {
                    printf("Authentication failed\n");
                    exit(1);
                }
            } else if (state == 2) {
                if (strncasecmp(p, "+OK", 3) == 0) {
                    printf("Logged in\n");
                } else if (strncasecmp(p, "-ERR", 4) == 0) {
                    printf("Login failed\n");
                    exit(1);
                }
            }
            p = strtok(NULL, "\r\n");
        }
    }

    return 0;
}