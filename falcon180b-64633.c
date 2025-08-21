//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 21
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_line[MAX_LINE];
    char recv_line[MAX_LINE];
    char *username = "anonymous";
    char *password = "anonymous@example.com";
    char *command = "STOR file.txt";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to %s:%d\n", inet_ntoa(server_addr.sin_addr), PORT);

    sprintf(send_line, "USER %s\r\n", username);
    send(sockfd, send_line, strlen(send_line), 0);

    sprintf(send_line, "PASS %s\r\n", password);
    send(sockfd, send_line, strlen(send_line), 0);

    sprintf(send_line, "TYPE A\r\n");
    send(sockfd, send_line, strlen(send_line), 0);

    sprintf(send_line, "MODE S\r\n");
    send(sockfd, send_line, strlen(send_line), 0);

    sprintf(send_line, "STOR %s\r\n", command);
    send(sockfd, send_line, strlen(send_line), 0);

    memset(recv_line, 0, MAX_LINE);
    recv(sockfd, recv_line, MAX_LINE, 0);

    printf("Server response: %s", recv_line);

    close(sockfd);

    return 0;
}