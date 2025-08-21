//Falcon-180B DATASET v1.0 Category: Email Client ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define SERVER_ADDRESS "localhost"

char *username = "your_username";
char *password = "your_password";

int main() {
    int sock = 0;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE];
    char send_buffer[MAX_LINE];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(1);
    }

    printf("Connected to %s on port %d\n", SERVER_ADDRESS, SERVER_PORT);

    while (1) {
        memset(buffer, 0, MAX_LINE);
        n = read(sock, buffer, MAX_LINE);
        if (n == 0) {
            printf("Server closed connection\n");
            break;
        }
        printf("Received: %s", buffer);

        strcat(send_buffer, "AUTH LOGIN\r\n");
        strcat(send_buffer, username);
        strcat(send_buffer, "\r\n");
        strcat(send_buffer, password);
        strcat(send_buffer, "\r\n");

        write(sock, send_buffer, strlen(send_buffer));

        memset(buffer, 0, MAX_LINE);
        n = read(sock, buffer, MAX_LINE);
        if (n == 0) {
            printf("Server closed connection\n");
            break;
        }
        printf("Received: %s", buffer);
    }

    close(sock);
    return 0;
}