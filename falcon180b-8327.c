//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 110
#define USER "your_username"
#define PASS "your_password"

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[1024];
    char username[64];
    char password[64];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
        printf("Error receiving from server\n");
        return 1;
    }

    printf("Received: %s\n", buffer);

    strcpy(username, USER);
    strcat(username, "\r\n");

    strcpy(password, PASS);
    strcat(password, "\r\n");

    send(sock, username, strlen(username), 0);
    send(sock, password, strlen(password), 0);

    if (recv(sock, buffer, sizeof(buffer), 0) == -1) {
        printf("Error receiving from server\n");
        return 1;
    }

    printf("Received: %s\n", buffer);

    close(sock);

    return 0;
}