//Falcon-180B DATASET v1.0 Category: Building a IMAP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024

void imap_login(int sock) {
    char *login_command = "LOGIN \"user@example.com\" \"password\"\r\n";
    send(sock, login_command, strlen(login_command), 0);
}

void imap_list(int sock) {
    char *list_command = "LIST \"\" \"*\"\r\n";
    send(sock, list_command, strlen(list_command), 0);
}

void imap_read_response(int sock, char *buffer) {
    char *response = NULL;
    int response_size = 0;
    char *token;

    while (1) {
        memset(buffer, 0, MAX_LINE_SIZE);
        if (recv(sock, buffer, MAX_LINE_SIZE, 0) <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        response_size = strlen(buffer);
        response = realloc(response, response_size + 1);
        strcat(response, buffer);

        token = strtok(response, "\r\n");
        if (token == NULL) {
            continue;
        }

        printf("%s", token);

        if (strcmp(token, "* OK") == 0) {
            break;
        }
    }
}

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(143);
    inet_pton(AF_INET, "imap.example.com", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    imap_login(sock);
    imap_list(sock);

    close(sock);

    return 0;
}