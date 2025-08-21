//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024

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

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "smtp.gmail.com", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to SMTP server.\n");

    while (1) {
        printf("Enter command: ");
        fgets(send_buffer, BUF_SIZE, stdin);
        send_buffer[strcspn(send_buffer, "\r\n")] = '\0';

        if (send(sockfd, send_buffer, strlen(send_buffer), 0) == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        memset(recv_buffer, 0, sizeof(recv_buffer));
        n = recv(sockfd, recv_buffer, BUF_SIZE, 0);
        if (n <= 0) {
            break;
        }

        printf("Received: %s", recv_buffer);
    }

    close(sockfd);
    return 0;
}