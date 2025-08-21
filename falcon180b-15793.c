//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char sendbuf[BUF_SIZE], recvbuf[BUF_SIZE];
    int portno = 25;
    char *ip = "localhost";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Error in socket creation\n");
        exit(1);
    }

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(portno);
    inet_pton(AF_INET, ip, &serveraddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        fprintf(stderr, "Error in connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command (HELO, MAIL FROM, RCPT TO, DATA, QUIT): ");
        fgets(sendbuf, BUF_SIZE, stdin);
        sendbuf[strcspn(sendbuf, "\r\n")] = '\0';

        if (strcmp(sendbuf, "HELO") == 0) {
            strcat(sendbuf, " localhost\r\n");
            n = send(sockfd, sendbuf, strlen(sendbuf), 0);
        } else if (strcmp(sendbuf, "MAIL FROM") == 0) {
            printf("Enter sender email address: ");
            fgets(sendbuf, BUF_SIZE, stdin);
            sendbuf[strcspn(sendbuf, "\r\n")] = '\0';
            strcat(sendbuf, "\r\n");
            n = send(sockfd, sendbuf, strlen(sendbuf), 0);
        } else if (strcmp(sendbuf, "RCPT TO") == 0) {
            printf("Enter recipient email address: ");
            fgets(sendbuf, BUF_SIZE, stdin);
            sendbuf[strcspn(sendbuf, "\r\n")] = '\0';
            strcat(sendbuf, "\r\n");
            n = send(sockfd, sendbuf, strlen(sendbuf), 0);
        } else if (strcmp(sendbuf, "DATA") == 0) {
            printf("Enter email body:\n");
            fgets(sendbuf, BUF_SIZE, stdin);
            sendbuf[strcspn(sendbuf, "\r\n")] = '\0';
            strcat(sendbuf, ".\r\n");
            n = send(sockfd, sendbuf, strlen(sendbuf), 0);
        } else if (strcmp(sendbuf, "QUIT") == 0) {
            strcat(sendbuf, "\r\n");
            n = send(sockfd, sendbuf, strlen(sendbuf), 0);
            break;
        } else {
            printf("Invalid command\n");
        }

        memset(recvbuf, 0, BUF_SIZE);
        n = recv(sockfd, recvbuf, BUF_SIZE, 0);
        printf("Received from server: %s", recvbuf);
    }

    close(sockfd);
    return 0;
}