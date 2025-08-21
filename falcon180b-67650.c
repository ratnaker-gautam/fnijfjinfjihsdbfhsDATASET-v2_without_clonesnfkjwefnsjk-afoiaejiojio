//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LINE_LENGTH 1024
#define SERVER_PORT 25
#define SERVER_ADDR "127.0.0.1"

int main() {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char send_buffer[MAX_LINE_LENGTH];
    char recv_buffer[MAX_LINE_LENGTH];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_buffer, 0, sizeof(send_buffer));
        printf("Enter message: ");
        fgets(send_buffer, sizeof(send_buffer), stdin);

        if (strcasecmp(send_buffer, "quit") == 0) {
            break;
        }

        n = send(sockfd, send_buffer, strlen(send_buffer), 0);
        if (n == -1) {
            printf("Error sending message\n");
            exit(1);
        }

        memset(recv_buffer, 0, sizeof(recv_buffer));
        n = recv(sockfd, recv_buffer, sizeof(recv_buffer), 0);
        if (n == -1) {
            printf("Error receiving message\n");
            exit(1);
        }

        printf("Server response: %s", recv_buffer);
    }

    close(sockfd);
    return 0;
}