//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE 1024
#define IMAP_PORT 143
#define USER "username"
#define PASS "password"

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    char buffer[MAX_LINE];
    char *token;
    char *login_cmd = "login ";
    char *logout_cmd = "logout\r\n";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("socket failed\n");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(IMAP_PORT);
    serveraddr.sin_addr.s_addr = inet_addr("localhost");

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("connect failed\n");
        exit(1);
    }

    printf("Connected to IMAP server\n");

    send(sockfd, login_cmd, strlen(login_cmd), 0);
    send(sockfd, USER, strlen(USER), 0);
    send(sockfd, "\r\n", 2, 0);

    recv(sockfd, buffer, MAX_LINE, 0);

    token = strtok(buffer, " ");
    while (token!= NULL) {
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }

    send(sockfd, PASS, strlen(PASS), 0);
    send(sockfd, "\r\n", 2, 0);

    recv(sockfd, buffer, MAX_LINE, 0);

    token = strtok(buffer, " ");
    while (token!= NULL) {
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }

    send(sockfd, logout_cmd, strlen(logout_cmd), 0);

    close(sockfd);

    return 0;
}