//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>

#define BUF_SIZE 1024
#define POP3_PORT 110
#define POP3_USER "user"
#define POP3_PASS "password"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char server_response[BUF_SIZE];
    char user_cmd[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to POP3 server.\n");

    while (1) {
        printf("Enter command: ");
        fgets(user_cmd, BUF_SIZE, stdin);
        user_cmd[strcspn(user_cmd, "\r\n")] = '\0'; // remove newline character

        if (send(sockfd, user_cmd, strlen(user_cmd), 0) == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        memset(server_response, 0, BUF_SIZE);
        if (recv(sockfd, server_response, BUF_SIZE, 0) == -1) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Server response: %s\n", server_response);
    }

    close(sockfd);
    return 0;
}