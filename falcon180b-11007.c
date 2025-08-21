//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE_LEN 1024
#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASS "password"
#define POP3_SERVER "pop3.example.com"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[MAX_LINE_LEN];
    char command[MAX_LINE_LEN];
    char response[MAX_LINE_LEN];
    char *token;
    int n;
    int i;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    serv_addr.sin_addr.s_addr = inet_addr(POP3_SERVER);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    sprintf(command, "USER %s\r\n", POP3_USER);
    send(sockfd, command, strlen(command), 0);

    while (1) {
        memset(buffer, 0, MAX_LINE_LEN);
        n = recv(sockfd, buffer, MAX_LINE_LEN, 0);
        if (n <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        strcat(buffer, "\n");
        printf("Received: %s", buffer);

        token = strtok(buffer, "\r\n");
        while (token!= NULL) {
            if (strcasecmp(token, "+OK") == 0) {
                printf("Success\n");
            } else if (strcasecmp(token, "-ERR") == 0) {
                printf("Error\n");
            }

            token = strtok(NULL, "\r\n");
        }
    }

    close(sockfd);
    return 0;
}