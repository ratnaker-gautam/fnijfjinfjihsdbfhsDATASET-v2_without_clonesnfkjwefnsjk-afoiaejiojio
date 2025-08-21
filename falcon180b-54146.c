//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define SERVER_ADDR "smtp.example.com"
#define USERNAME "username@example.com"
#define PASSWORD "password"

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[MAX_LINE];
    int bytes_received;
    char *cmd;
    char *auth_string;
    char *helo_string;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("Connected to SMTP server.\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        bytes_received = recv(sock, buffer, MAX_LINE, 0);
        if (bytes_received <= 0) {
            perror("recv");
            exit(1);
        }
        printf("Received %d bytes: %s", bytes_received, buffer);

        if (strstr(buffer, "220")!= NULL) {
            helo_string = "HELO example.com\r\n";
            send(sock, helo_string, strlen(helo_string), 0);
            printf("Sent HELO command.\n");
        } else if (strstr(buffer, "250")!= NULL) {
            auth_string = "AUTH LOGIN\r\n";
            send(sock, auth_string, strlen(auth_string), 0);
            printf("Sent AUTH LOGIN command.\n");
        } else if (strstr(buffer, "334")!= NULL) {
            cmd = "USER username@example.com\r\n";
            send(sock, cmd, strlen(cmd), 0);
            printf("Sent USER command.\n");
        } else if (strstr(buffer, "235")!= NULL) {
            cmd = "PASS password\r\n";
            send(sock, cmd, strlen(cmd), 0);
            printf("Sent PASS command.\n");
        } else if (strstr(buffer, "250")!= NULL) {
            printf("Authentication successful.\n");
            break;
        }
    }

    close(sock);
    return 0;
}