//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define PORT 21
#define USER "anonymous"
#define PASS "anonymous@example.com"
#define CWD "pub"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char buffer[MAX_LINE];
    char username[MAX_LINE];
    char password[MAX_LINE];
    char command[MAX_LINE];
    char response[MAX_LINE];

    // Connect to FTP server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error opening socket\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "ftp.example.com", &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    // Login to FTP server
    sprintf(buffer, "USER %s\r\n", USER);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, response, MAX_LINE, 0);

    sprintf(buffer, "PASS %s\r\n", PASS);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, response, MAX_LINE, 0);

    // Change working directory
    sprintf(buffer, "CWD %s\r\n", CWD);
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, response, MAX_LINE, 0);

    // List directory contents
    sprintf(buffer, "LIST\r\n");
    send(sock, buffer, strlen(buffer), 0);
    recv(sock, response, MAX_LINE, 0);

    printf("Directory listing:\n%s", response);

    // Close connection to FTP server
    close(sock);

    return 0;
}