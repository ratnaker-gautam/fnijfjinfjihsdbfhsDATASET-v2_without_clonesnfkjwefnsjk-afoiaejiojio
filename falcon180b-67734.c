//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 110
#define USER "your_username"
#define PASS "your_password"

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    char buffer[1024];
    sprintf(buffer, "USER %s\r\n", USER);
    send(sock, buffer, strlen(buffer), 0);

    char response[1024];
    memset(response, 0, sizeof(response));
    int bytes_received = recv(sock, response, sizeof(response), 0);
    if (bytes_received <= 0) {
        printf("Error receiving response\n");
        close(sock);
        return 1;
    }

    printf("Server response: %s\n", response);

    sprintf(buffer, "PASS %s\r\n", PASS);
    send(sock, buffer, strlen(buffer), 0);

    memset(response, 0, sizeof(response));
    bytes_received = recv(sock, response, sizeof(response), 0);
    if (bytes_received <= 0) {
        printf("Error receiving response\n");
        close(sock);
        return 1;
    }

    printf("Server response: %s\n", response);

    char command[1024];
    sprintf(command, "LIST\r\n");
    send(sock, command, strlen(command), 0);

    memset(response, 0, sizeof(response));
    bytes_received = recv(sock, response, sizeof(response), 0);
    if (bytes_received <= 0) {
        printf("Error receiving response\n");
        close(sock);
        return 1;
    }

    printf("Server response: %s\n", response);

    close(sock);
    return 0;
}