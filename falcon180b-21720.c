//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 21
#define MAX_LINE 1024

void die(const char *s) {
    perror(s);
    exit(1);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        die("socket");
    }

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        die("connect");
    }

    char username[MAX_LINE];
    char password[MAX_LINE];

    printf("Enter username: ");
    fgets(username, MAX_LINE, stdin);
    username[strcspn(username, "\r\n")] = '\0';

    printf("Enter password: ");
    fgets(password, MAX_LINE, stdin);
    password[strcspn(password, "\r\n")] = '\0';

    char login[MAX_LINE];
    snprintf(login, MAX_LINE, "USER %s\r\n", username);
    send(sock, login, strlen(login), 0);

    char auth[MAX_LINE];
    snprintf(auth, MAX_LINE, "PASS %s\r\n", password);
    send(sock, auth, strlen(auth), 0);

    char response[MAX_LINE];
    while (recv(sock, response, MAX_LINE, 0) > 0) {
        response[strcspn(response, "\r\n")] = '\0';
        printf("%s", response);
    }

    close(sock);
    return 0;
}