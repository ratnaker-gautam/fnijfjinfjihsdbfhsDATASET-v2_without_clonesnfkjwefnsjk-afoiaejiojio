//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 21
#define BUFFER_SIZE 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "ftp.example.com", &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address\n");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    char login[100];
    snprintf(login, sizeof(login), "USER %s\r\n", USERNAME);
    if (send(sock, login, strlen(login), 0) == -1) {
        perror("send");
        return 1;
    }

    char password[100];
    snprintf(password, sizeof(password), "PASS %s\r\n", PASSWORD);
    if (send(sock, password, strlen(password), 0) == -1) {
        perror("send");
        return 1;
    }

    char response[BUFFER_SIZE];
    while (recv(sock, response, BUFFER_SIZE, 0)!= 0) {
        response[strcspn(response, "\r\n")] = '\0';
        printf("%s", response);
    }

    close(sock);
    return 0;
}