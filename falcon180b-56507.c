//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 143
#define USER "username"
#define PASS "password"

#define MAX_LINE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendline[MAX_LINE], recvline[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send(sockfd, USER, strlen(USER), 0);
    send(sockfd, "\r\n", 2, 0);

    while (1) {
        bzero(recvline, MAX_LINE);
        n = read(sockfd, recvline, MAX_LINE);
        if (n <= 0) {
            printf("Error reading from server\n");
            exit(1);
        }

        if (strstr(recvline, ". OK")!= NULL) {
            printf("Login successful\n");
            break;
        }
    }

    send(sockfd, PASS, strlen(PASS), 0);
    send(sockfd, "\r\n", 2, 0);

    while (1) {
        bzero(recvline, MAX_LINE);
        n = read(sockfd, recvline, MAX_LINE);
        if (n <= 0) {
            printf("Error reading from server\n");
            exit(1);
        }

        if (strstr(recvline, ". OK")!= NULL) {
            printf("Login successful\n");
            break;
        }
    }

    while (1) {
        printf("Enter command: ");
        fgets(sendline, MAX_LINE, stdin);
        send(sockfd, sendline, strlen(sendline), 0);
        bzero(recvline, MAX_LINE);
        n = read(sockfd, recvline, MAX_LINE);
        if (n <= 0) {
            printf("Error reading from server\n");
            exit(1);
        }
        printf("Received: %s", recvline);
    }

    close(sockfd);
    return 0;
}