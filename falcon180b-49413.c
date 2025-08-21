//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BUF_SIZE 1024
#define PORT 21
#define USER "anonymous"
#define PASS "anonymous@example.com"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE];
    char command[BUF_SIZE];
    char response[BUF_SIZE];

    // Connect to server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "ftp.example.com", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    // Login to server
    send(sock, USER, strlen(USER), 0);
    send(sock, PASS, strlen(PASS), 0);

    // Receive welcome message
    memset(buffer, 0, BUF_SIZE);
    recv(sock, buffer, BUF_SIZE, 0);
    printf("%s\n", buffer);

    // Loop for user input and server response
    while (1) {
        printf("Enter command: ");
        fgets(command, BUF_SIZE, stdin);
        send(sock, command, strlen(command), 0);

        // Receive server response
        memset(response, 0, BUF_SIZE);
        recv(sock, response, BUF_SIZE, 0);
        printf("%s\n", response);

        // Check for exit command
        if (strcmp(command, "bye") == 0) {
            break;
        }
    }

    // Close socket
    close(sock);
    return 0;
}