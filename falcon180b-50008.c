//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>

#define BUF_SIZE 1024
#define PORT 21
#define FTP_USER "anonymous"
#define FTP_PASS "anonymous@example.com"

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serveraddr;
    char recv_buffer[BUF_SIZE];
    char send_buffer[BUF_SIZE];
    int n;
    int portno = PORT;
    char *username = FTP_USER;
    char *password = FTP_PASS;
    char *host = "ftp.example.com";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        die("socket failed");

    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    inet_pton(AF_INET, host, &serveraddr.sin_addr);
    serveraddr.sin_port = htons(portno);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0)
        die("connect failed");

    printf("Connected to %s:%d\n", host, portno);

    if (send(sockfd, username, strlen(username), 0) < 0 ||
        send(sockfd, password, strlen(password), 0) < 0 ||
        send(sockfd, "USER ", 5, 0) < 0 ||
        send(sockfd, "PASS ", 5, 0) < 0)
        die("send failed");

    while (1) {
        memset(recv_buffer, 0, BUF_SIZE);
        if ((n = recv(sockfd, recv_buffer, BUF_SIZE, 0)) < 0)
            die("recv failed");
        printf("Received %d bytes: %s\n", n, recv_buffer);
    }

    return 0;
}