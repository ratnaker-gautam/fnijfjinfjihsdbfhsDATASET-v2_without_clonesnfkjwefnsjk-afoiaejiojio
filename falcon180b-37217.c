//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 21
#define BUFFER_SIZE 1024
#define USER "anonymous"
#define PASS "anonymous@example.com"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    char *response;
    char command[100];
    char file_name[100];
    int file;
    int bytes_read;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("ftp.example.com");

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    printf("Connected to server!\n");

    send(sock, USER, strlen(USER), 0);
    send(sock, PASS, strlen(PASS), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes_read <= 0) {
            printf("Disconnected from server.\n");
            break;
        }

        response = strtok(buffer, "\r\n");

        if (response == NULL) {
            continue;
        }

        printf("%s", response);

        if (strncmp(response, "220", 3) == 0) {
            printf("Welcome message received.\n");
        } else if (strncmp(response, "331", 3) == 0) {
            printf("Password accepted.\n");
        } else if (strncmp(response, "230", 3) == 0) {
            printf("Login successful.\n");
        } else if (strncmp(response, "257", 3) == 0) {
            printf("Directory changed.\n");
        } else if (strncmp(response, "200", 3) == 0) {
            printf("Command successful.\n");
        } else if (strncmp(response, "550", 3) == 0) {
            printf("Command failed.\n");
        } else if (strncmp(response, "426", 3) == 0) {
            printf("Connection closed.\n");
            break;
        }
    }

    close(sock);

    return 0;
}