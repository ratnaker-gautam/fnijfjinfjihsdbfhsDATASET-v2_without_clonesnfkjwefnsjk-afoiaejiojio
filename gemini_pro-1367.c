//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 143
#define SERVER_ADDR "127.0.0.1"
#define BUF_SIZE 1024

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send the username and password
    char buf[BUF_SIZE];
    sprintf(buf, "USER username\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }
    if (recv(sock, buf, BUF_SIZE, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    sprintf(buf, "PASS password\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }
    if (recv(sock, buf, BUF_SIZE, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // List the mailboxes
    sprintf(buf, "LIST \"\" *\r\n");
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }
    while (1) {
        if (recv(sock, buf, BUF_SIZE, 0) < 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }
        if (strcmp(buf, ".\r\n") == 0) {
            break;
        }
        printf("%s", buf);
    }

    // Close the socket
    close(sock);

    return 0;
}