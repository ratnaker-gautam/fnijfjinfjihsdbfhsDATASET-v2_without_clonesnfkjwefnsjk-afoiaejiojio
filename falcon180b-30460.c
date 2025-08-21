//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024
#define POP3_PORT 110
#define USER "user"
#define PASS "pass"
#define SERVER "localhost"

int main() {
    int sock, res;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE_LENGTH];
    char *response;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    // Connect to server
    res = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (res == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send username
    res = send(sock, USER, strlen(USER), 0);
    if (res == -1) {
        printf("Error sending username\n");
        exit(1);
    }

    // Get response
    res = recv(sock, buffer, MAX_LINE_LENGTH, 0);
    if (res == -1) {
        printf("Error receiving response\n");
        exit(1);
    }
    response = strtok(buffer, "\r\n");

    // Send password
    res = send(sock, PASS, strlen(PASS), 0);
    if (res == -1) {
        printf("Error sending password\n");
        exit(1);
    }

    // Get response
    res = recv(sock, buffer, MAX_LINE_LENGTH, 0);
    if (res == -1) {
        printf("Error receiving response\n");
        exit(1);
    }
    response = strtok(buffer, "\r\n");

    // Send LIST command
    res = send(sock, "LIST\r\n", strlen("LIST\r\n"), 0);
    if (res == -1) {
        printf("Error sending LIST command\n");
        exit(1);
    }

    // Get response
    res = recv(sock, buffer, MAX_LINE_LENGTH, 0);
    if (res == -1) {
        printf("Error receiving response\n");
        exit(1);
    }
    response = strtok(buffer, "\r\n");

    // Print response
    printf("Response: %s\n", response);

    // Close socket
    close(sock);

    return 0;
}