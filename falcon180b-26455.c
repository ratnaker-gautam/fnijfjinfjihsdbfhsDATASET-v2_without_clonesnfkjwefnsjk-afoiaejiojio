//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 110
#define USER "username"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int user_state = 0;
    int pass_state = 0;
    int quit_state = 0;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("%s", buffer);

        if (user_state == 0 && strstr(buffer, "+OK")) {
            printf("USER %s\n", USER);
            user_state = 1;
        } else if (user_state == 1 && strstr(buffer, "+OK")) {
            printf("PASS %s\n", PASS);
            pass_state = 1;
        } else if (pass_state == 1 && strstr(buffer, "+OK")) {
            printf("LIST\n");
        } else if (pass_state == 1 && strstr(buffer, "+OK")) {
            printf("RETR 1\n");
        } else if (pass_state == 1 && strstr(buffer, "+OK")) {
            printf("DELE 1\n");
        } else if (pass_state == 1 && strstr(buffer, "+OK")) {
            printf("QUIT\n");
            quit_state = 1;
        } else if (quit_state == 1 && strstr(buffer, "+OK")) {
            close(sock);
            exit(0);
        }
    }

    return 0;
}