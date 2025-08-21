//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 110
#define USER "username"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sock, n;
    struct sockaddr_in server_addr;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    char *cmd = "USER %s\r\n";
    sprintf(buffer, cmd, USER);
    send(sock, buffer, strlen(buffer), 0);

    char *response = recv(sock, buffer, 1024, 0);
    printf("Server response: %s\n", response);

    char *cmd_pass = "PASS %s\r\n";
    sprintf(buffer, cmd_pass, PASS);
    send(sock, buffer, strlen(buffer), 0);

    response = recv(sock, buffer, 1024, 0);
    printf("Server response: %s\n", response);

    char *cmd_list = "LIST\r\n";
    send(sock, cmd_list, strlen(cmd_list), 0);

    response = recv(sock, buffer, 1024, 0);
    printf("Server response: %s\n", response);

    close(sock);
    return 0;
}