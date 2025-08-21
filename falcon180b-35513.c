//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void error(const char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <IP address> <username> <password>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error("socket");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(21);
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error("connect");
    }

    char login_message[BUFFER_SIZE];
    sprintf(login_message, "USER %s\r\n", username);
    send(sock, login_message, strlen(login_message), 0);

    char password_message[BUFFER_SIZE];
    sprintf(password_message, "PASS %s\r\n", password);
    send(sock, password_message, strlen(password_message), 0);

    char welcome_message[BUFFER_SIZE];
    recv(sock, welcome_message, BUFFER_SIZE, 0);
    printf("Welcome message: %s", welcome_message);

    return 0;
}