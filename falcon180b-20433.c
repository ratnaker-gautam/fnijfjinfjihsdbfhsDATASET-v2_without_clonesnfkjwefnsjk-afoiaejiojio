//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define POP3_PORT 110
#define POP3_USER "username"
#define POP3_PASS "password"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[MAX_COMMAND_LENGTH];
    char response[MAX_COMMAND_LENGTH];
    char *command;
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to POP3 server\n");

    // Send USER command
    sprintf(buffer, "USER %s\r\n", POP3_USER);
    send(sock, buffer, strlen(buffer), 0);

    // Receive server response
    memset(response, 0, sizeof(response));
    n = recv(sock, response, sizeof(response), 0);
    if (n <= 0) {
        printf("Error receiving response\n");
        return 1;
    }
    printf("Server response: %s", response);

    // Send PASS command
    sprintf(buffer, "PASS %s\r\n", POP3_PASS);
    send(sock, buffer, strlen(buffer), 0);

    // Receive server response
    memset(response, 0, sizeof(response));
    n = recv(sock, response, sizeof(response), 0);
    if (n <= 0) {
        printf("Error receiving response\n");
        return 1;
    }
    printf("Server response: %s", response);

    // Close connection
    close(sock);

    return 0;
}