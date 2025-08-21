//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define POP3_PORT 110
#define POP3_USER "your_username"
#define POP3_PASS "your_password"
#define BUFFER_SIZE 1024

int main(void) {
    int sockfd;
    struct sockaddr_in server_addr;
    char recv_buffer[BUFFER_SIZE];
    char send_buffer[MAX_COMMAND_LENGTH];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "localhost", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to POP3 server.\n");

    while (1) {
        memset(send_buffer, 0, MAX_COMMAND_LENGTH);
        printf("Enter command: ");
        fgets(send_buffer, MAX_COMMAND_LENGTH, stdin);

        if (send(sockfd, send_buffer, strlen(send_buffer), 0) == -1) {
            perror("send");
            exit(1);
        }

        memset(recv_buffer, 0, BUFFER_SIZE);
        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        if (n <= 0) {
            perror("recv");
            exit(1);
        }

        printf("Server response: %s\n", recv_buffer);
    }

    close(sockfd);
    return 0;
}