//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char sendline[MAX_LINE];
    char recvline[MAX_LINE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: socket creation failed\n");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error: connection failed\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(sendline, MAX_LINE, stdin);

        if (strncmp(sendline, "USER", 4) == 0) {
            sendline[strlen(sendline) - 1] = '\0';
            strcat(sendline, "\r\n");
            send(sockfd, sendline, strlen(sendline), 0);
        } else if (strncmp(sendline, "PASS", 4) == 0) {
            sendline[strlen(sendline) - 1] = '\0';
            strcat(sendline, "\r\n");
            send(sockfd, sendline, strlen(sendline), 0);
        } else if (strncmp(sendline, "LIST", 4) == 0) {
            sendline[strlen(sendline) - 1] = '\0';
            strcat(sendline, "\r\n");
            send(sockfd, sendline, strlen(sendline), 0);
        } else if (strncmp(sendline, "RETR", 4) == 0) {
            sendline[strlen(sendline) - 1] = '\0';
            strcat(sendline, "\r\n");
            send(sockfd, sendline, strlen(sendline), 0);
        } else if (strncmp(sendline, "QUIT", 4) == 0) {
            sendline[strlen(sendline) - 1] = '\0';
            strcat(sendline, "\r\n");
            send(sockfd, sendline, strlen(sendline), 0);
            break;
        }
    }

    close(sockfd);
    return 0;
}