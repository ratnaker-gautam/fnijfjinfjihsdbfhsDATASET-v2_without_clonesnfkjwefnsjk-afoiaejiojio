//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_LINE 1024

int main() {
    int sockfd;
    struct sockaddr_in server;
    char buffer[MAX_LINE];
    char *ptr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to SMTP server\n");

    while (1) {
        printf("Enter command: ");
        fgets(buffer, MAX_LINE, stdin);

        ptr = strtok(buffer, "\n");
        if (ptr == NULL) {
            continue;
        }

        if (strcmp(ptr, "HELO") == 0) {
            send(sockfd, "HELO\r\n", strlen("HELO\r\n"), 0);
        } else if (strcmp(ptr, "MAIL FROM") == 0) {
            ptr = strtok(NULL, " ");
            send(sockfd, "MAIL FROM:<", strlen("MAIL FROM:<"), 0);
            send(sockfd, ptr, strlen(ptr), 0);
            send(sockfd, ">\r\n", strlen(">"), 0);
        } else if (strcmp(ptr, "RCPT TO") == 0) {
            ptr = strtok(NULL, " ");
            send(sockfd, "RCPT TO:<", strlen("RCPT TO:<"), 0);
            send(sockfd, ptr, strlen(ptr), 0);
            send(sockfd, ">\r\n", strlen(">"), 0);
        } else if (strcmp(ptr, "DATA") == 0) {
            send(sockfd, "DATA\r\n", strlen("DATA\r\n"), 0);
            while (1) {
                printf("Enter message body: ");
                fgets(buffer, MAX_LINE, stdin);
                send(sockfd, buffer, strlen(buffer), 0);
                if (strncmp(buffer, ".\r\n", strlen(".\r\n")) == 0) {
                    break;
                }
            }
            send(sockfd, "\r\n.\r\n", strlen("\r\n.\r\n"), 0);
        } else if (strcmp(ptr, "QUIT") == 0) {
            send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0);
            break;
        }
    }

    close(sockfd);
    return 0;
}