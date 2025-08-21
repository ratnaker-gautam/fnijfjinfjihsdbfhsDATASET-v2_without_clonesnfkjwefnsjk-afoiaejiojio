//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define SERVER "smtp.gmail.com"

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendline[MAX_LINE];
    char recvline[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    printf("Connected to SMTP server\n");

    while (1) {
        printf("Enter command: ");
        fgets(sendline, MAX_LINE, stdin);
        send(sockfd, sendline, strlen(sendline), 0);

        bzero(recvline, MAX_LINE);
        n = recv(sockfd, recvline, MAX_LINE, 0);
        if (n <= 0) {
            printf("Error receiving data\n");
            exit(0);
        }

        printf("Received: %s", recvline);
    }

    close(sockfd);
    return 0;
}