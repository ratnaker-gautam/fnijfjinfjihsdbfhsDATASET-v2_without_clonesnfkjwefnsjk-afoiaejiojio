//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: satisfied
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
#define USERNAME "your_username"
#define PASSWORD "your_password"
#define SERVER_ADDRESS "pop.gmail.com"

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_line[MAX_LINE], recv_line[MAX_LINE];
    char *token;
    int state = 0;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    send(sockfd, "USER ", 5, 0);
    send(sockfd, USERNAME, strlen(USERNAME), 0);
    send(sockfd, "\r\n", 2, 0);

    while ((n = recv(sockfd, recv_line, MAX_LINE, 0)) > 0) {
        recv_line[n] = '\0';
        printf("%s", recv_line);

        token = strtok(recv_line, "\r\n");
        while (token!= NULL) {
            if (state == 0) {
                if (strcasecmp(token, "+OK") == 0) {
                    state = 1;
                    printf("Authentication successful\n");
                }
            } else if (state == 1) {
                if (strcasecmp(token, "+OK") == 0) {
                    printf("Successfully logged in\n");
                } else if (strcasecmp(token, "+ERR") == 0) {
                    printf("Login failed\n");
                }
            }

            token = strtok(NULL, "\r\n");
        }
    }

    close(sockfd);
    return 0;
}