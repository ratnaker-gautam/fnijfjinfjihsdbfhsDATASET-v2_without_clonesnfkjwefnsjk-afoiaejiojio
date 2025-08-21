//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 21
#define BUF_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char *server_ip = "127.0.0.1";
    char buffer[BUF_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    char *username = "anonymous";
    char *password = "password@example.com";
    char login_command[BUF_SIZE];
    sprintf(login_command, "USER %s\r\n", username);
    send(sockfd, login_command, strlen(login_command), 0);
    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    sprintf(login_command, "PASS %s\r\n", password);
    send(sockfd, login_command, strlen(login_command), 0);
    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    char *command = "LIST\r\n";
    send(sockfd, command, strlen(command), 0);
    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n < 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Directory listing:\n%s", buffer);

    close(sockfd);
    return 0;
}