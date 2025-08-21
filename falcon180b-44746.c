//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define POP3_PORT 110
#define USER "username"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in serv_addr;
    char send_line[MAX_LINE];
    char recv_line[MAX_LINE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "localhost", &serv_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Authenticate with server
    sprintf(send_line, "USER %s\r\n", USER);
    send(sock, send_line, strlen(send_line), 0);
    recv(sock, recv_line, MAX_LINE, 0);

    sprintf(send_line, "PASS %s\r\n", PASS);
    send(sock, send_line, strlen(send_line), 0);
    recv(sock, recv_line, MAX_LINE, 0);

    // Retrieve list of messages
    sprintf(send_line, "LIST\r\n");
    send(sock, send_line, strlen(send_line), 0);
    recv(sock, recv_line, MAX_LINE, 0);

    // Print list of messages
    printf("Messages:\n%s", recv_line);

    // Close socket
    close(sock);

    return 0;
}