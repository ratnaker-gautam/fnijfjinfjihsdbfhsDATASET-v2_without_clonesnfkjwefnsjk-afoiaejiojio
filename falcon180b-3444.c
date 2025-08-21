//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: Cyberpunk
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
#define HOST "localhost"

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char *argv[]) {
    int socket_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd == -1) {
        die("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        die("connect failed");
    }

    printf("Connected to %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    char username[BUFFER_SIZE];
    char password[BUFFER_SIZE];

    printf("Enter username: ");
    fgets(username, BUFFER_SIZE, stdin);
    username[strcspn(username, "\r\n")] = '\0';

    printf("Enter password: ");
    fgets(password, BUFFER_SIZE, stdin);
    password[strcspn(password, "\r\n")] = '\0';

    char command[BUFFER_SIZE];
    sprintf(command, "USER %s\r\n", username);
    send(socket_fd, command, strlen(command), 0);

    char response[BUFFER_SIZE];
    recv(socket_fd, response, BUFFER_SIZE, 0);
    printf("Response: %s", response);

    sprintf(command, "PASS %s\r\n", password);
    send(socket_fd, command, strlen(command), 0);

    recv(socket_fd, response, BUFFER_SIZE, 0);
    printf("Response: %s", response);

    char list_command[BUFFER_SIZE];
    sprintf(list_command, "LIST\r\n");
    send(socket_fd, list_command, strlen(list_command), 0);

    recv(socket_fd, response, BUFFER_SIZE, 0);
    printf("Response: %s", response);

    close(socket_fd);

    return 0;
}