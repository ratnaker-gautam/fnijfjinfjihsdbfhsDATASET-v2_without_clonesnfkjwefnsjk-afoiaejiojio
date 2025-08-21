//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error("socket failed");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("connect failed");
    }

    printf("Connected to FTP server\n");

    char *login = "USER anonymous\r\n";
    send(sockfd, login, strlen(login), 0);

    char *pass = "PASS anonymous\r\n";
    send(sockfd, pass, strlen(pass), 0);

    char *cmd = "PWD\r\n";
    send(sockfd, cmd, strlen(cmd), 0);

    memset(recv_buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        error("recv failed");
    }

    printf("Current directory: %s\n", recv_buffer);

    char *dir = "LS\r\n";
    send(sockfd, dir, strlen(dir), 0);

    memset(recv_buffer, 0, BUFFER_SIZE);
    bytes_received = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        error("recv failed");
    }

    printf("Directory listing:\n%s", recv_buffer);

    close(sockfd);
    return 0;
}