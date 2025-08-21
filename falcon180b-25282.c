//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define PORT 21
#define BUFFER_SIZE 1024
#define USER_NAME "anonymous"
#define PASS_WORD "anonymous@example.com"

char *get_command(char *line) {
    char *command = strtok(line, " ");
    return command;
}

char *get_argument(char *line, int arg_num) {
    char *argument = strtok(NULL, " ");
    while (--arg_num > 0) {
        argument = strtok(NULL, " ");
    }
    return argument;
}

void send_command(int sock, char *command) {
    char buffer[BUFFER_SIZE];
    strcpy(buffer, command);
    strcat(buffer, "\r\n");
    send(sock, buffer, strlen(buffer), 0);
}

void receive_response(int sock, char *response) {
    char buffer[BUFFER_SIZE];
    bzero(buffer, BUFFER_SIZE);
    recv(sock, buffer, BUFFER_SIZE, 0);
    strcpy(response, buffer);
}

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("ftp.example.com");

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    send_command(sock, "USER ");
    receive_response(sock, response);
    printf("Response: %s\n", response);

    send_command(sock, "PASS ");
    receive_response(sock, response);
    printf("Response: %s\n", response);

    send_command(sock, "QUIT");
    receive_response(sock, response);
    printf("Response: %s\n", response);

    close(sock);
    return 0;
}