//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define PORT 110
#define TRUE 1
#define FALSE 0
#define USER "user"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sockfd = 0, n = 0;
    struct sockaddr_in serv_addr;
    char sendline[MAX_LINE];
    char recvline[MAX_LINE];
    int status;
    char *p;
    char *token;
    char *user = USER;
    char *pass = PASS;
    char *host = "localhost";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, host, &serv_addr.sin_addr);

    status = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (status < 0) {
        printf("connect failed\n");
        exit(1);
    }

    p = strtok(recvline, " ");
    while (p!= NULL) {
        if (strcmp(p, "+OK") == 0) {
            printf("Login successful\n");
            break;
        }
        p = strtok(NULL, " ");
    }

    if (p == NULL) {
        printf("Login failed\n");
        close(sockfd);
        exit(1);
    }

    while (1) {
        printf("Enter command: ");
        fgets(sendline, MAX_LINE, stdin);
        n = send(sockfd, sendline, strlen(sendline), 0);
        if (n < 0) {
            printf("send failed\n");
            exit(1);
        }
        memset(recvline, 0, sizeof(recvline));
        n = recv(sockfd, recvline, MAX_LINE, 0);
        if (n < 0) {
            printf("recv failed\n");
            exit(1);
        }
        printf("Received: %s\n", recvline);
    }

    close(sockfd);

    return 0;
}