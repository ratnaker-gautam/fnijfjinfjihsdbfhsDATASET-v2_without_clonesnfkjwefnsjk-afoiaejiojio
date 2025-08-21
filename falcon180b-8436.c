//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUF_SIZE 1024
#define USER "username"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUF_SIZE];
    char recv_buffer[BUF_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("ftp.example.com");
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to FTP server\n");

    sprintf(send_buffer, "USER %s\r\n", USER);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    n = recv(sockfd, recv_buffer, BUF_SIZE, 0);
    if (n <= 0) {
        printf("FTP server disconnected\n");
        exit(EXIT_FAILURE);
    }

    printf("Server response: %s", recv_buffer);

    sprintf(send_buffer, "PASS %s\r\n", PASS);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    n = recv(sockfd, recv_buffer, BUF_SIZE, 0);
    if (n <= 0) {
        printf("FTP server disconnected\n");
        exit(EXIT_FAILURE);
    }

    printf("Server response: %s", recv_buffer);

    close(sockfd);
    return 0;
}