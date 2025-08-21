//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define POP3_PORT 110
#define USERNAME "your_username"
#define PASSWORD "your_password"
#define SERVER "pop3.example.com"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send(sockfd, "USER ", 5, 0);
    send(sockfd, USERNAME, strlen(USERNAME), 0);
    send(sockfd, "\r\n", 2, 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        if ((n = recv(sockfd, buffer, BUFFER_SIZE, 0)) == -1) {
            printf("Error receiving data\n");
            exit(1);
        }
        printf("Received data: %s", buffer);

        if (strstr(buffer, "+OK")) {
            send(sockfd, "PASS ", 5, 0);
            send(sockfd, PASSWORD, strlen(PASSWORD), 0);
            send(sockfd, "\r\n", 2, 0);
        } else if (strstr(buffer, "+OK")) {
            send(sockfd, "LIST\r\n", 6, 0);
        } else if (strstr(buffer, "+OK")) {
            send(sockfd, "RETR 1\r\n", 9, 0);
        } else if (strstr(buffer, "+OK")) {
            send(sockfd, "DELE 1\r\n", 9, 0);
        } else if (strstr(buffer, "+OK")) {
            send(sockfd, "QUIT\r\n", 6, 0);
            break;
        }
    }

    close(sockfd);
    return 0;
}