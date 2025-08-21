//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAXLINE 1024
#define PORT 110

int main(int argc, char *argv[]) {
    int sockfd, n;
    char recvline[MAXLINE];
    char sendline[MAXLINE];
    char *ptr;
    struct sockaddr_in servaddr;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    puts("Waiting for connection...");

    int newsockfd = accept(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    puts("Connected");

    while (1) {
        bzero(recvline, MAXLINE);
        bzero(sendline, MAXLINE);
        n = read(newsockfd, recvline, MAXLINE);
        if (n < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        recvline[n] = '\0';
        printf("Received: %s\n", recvline);

        ptr = strtok(recvline, "\r\n");
        while (ptr!= NULL) {
            if (strcmp(ptr, "USER") == 0) {
                strcat(sendline, "+OK\r\n");
            } else if (strcmp(ptr, "PASS") == 0) {
                strcat(sendline, "+OK\r\n");
            } else if (strcmp(ptr, "STAT") == 0) {
                strcat(sendline, "+OK 0 0\r\n");
            } else if (strcmp(ptr, "LIST") == 0) {
                strcat(sendline, "+OK\r\n");
            } else if (strcmp(ptr, "RETR") == 0) {
                strcat(sendline, "+OK\r\n");
            } else if (strcmp(ptr, "DELE") == 0) {
                strcat(sendline, "+OK\r\n");
            } else if (strcmp(ptr, "RSET") == 0) {
                strcat(sendline, "+OK\r\n");
            } else if (strcmp(ptr, "NOOP") == 0) {
                strcat(sendline, "+OK\r\n");
            } else if (strcmp(ptr, "QUIT") == 0) {
                strcat(sendline, "+OK\r\n");
            }
            ptr = strtok(NULL, "\r\n");
        }

        send(newsockfd, sendline, strlen(sendline), 0);
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}