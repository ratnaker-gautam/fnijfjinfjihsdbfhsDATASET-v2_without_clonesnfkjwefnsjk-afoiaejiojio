//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define POP3_PORT 110
#define USER "username"
#define PASS "password"

int main() {
    int sockfd, n;
    char sendline[MAX_LINE], recvline[MAX_LINE];
    struct sockaddr_in servaddr;
    char *host = "pop.gmail.com";

    printf("Connecting to POP3 server...\n");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, host, &servaddr.sin_addr);

    printf("Connecting to %s:%d...\n", host, POP3_PORT);
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1) {
        sendline[0] = 0;
        printf("Enter command: ");
        fgets(sendline, MAX_LINE, stdin);

        if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
            printf("Error sending command\n");
            exit(1);
        }

        memset(recvline, 0, sizeof(recvline));
        n = recv(sockfd, recvline, MAX_LINE, 0);
        if (n < 0) {
            printf("Error receiving response\n");
            exit(1);
        }

        printf("Server response: %s", recvline);

        if (strstr(recvline, "OK")) {
            printf("\nCommand executed successfully.\n");
        } else if (strstr(recvline, "ERR")) {
            printf("\nError executing command.\n");
        }
    }

    close(sockfd);
    return 0;
}