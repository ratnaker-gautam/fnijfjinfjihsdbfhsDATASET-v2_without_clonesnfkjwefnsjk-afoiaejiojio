//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[BUF_SIZE];
    char *login = "USER ";
    char *pass = "PASS ";
    char *cmd = "CAPA ";
    char *resp;
    int len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(110);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to POP3 server\n");

    send(sockfd, login, strlen(login), 0);
    send(sockfd, pass, strlen(pass), 0);

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        n = recv(sockfd, buffer, BUF_SIZE, 0);
        if (n <= 0) {
            printf("Disconnected from POP3 server\n");
            break;
        }

        resp = strtok(buffer, "\r\n");
        if (resp == NULL) {
            continue;
        }

        len = strlen(resp);
        if (len >= 3 && strncasecmp(resp, "+OK", 3) == 0) {
            printf("Server response: %s\n", resp);
        } else {
            printf("Server response: %s\n", resp);
        }
    }

    close(sockfd);
    return 0;
}