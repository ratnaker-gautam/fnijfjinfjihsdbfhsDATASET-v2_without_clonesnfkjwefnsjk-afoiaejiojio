//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 25
#define SERVER_ADDRESS "smtp.gmail.com"

void error(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int client_socket;
    struct sockaddr_in server_address;
    char buffer[BUFFER_SIZE];
    char *message = "SUBJECT: Test Message\r\n\r\nThis is a test message.\r\n";

    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_ADDRESS, &server_address.sin_addr) <= 0) {
        error("invalid address/port");
    }

    if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        error("connect failed");
    }

    printf("Connected to %s:%d\n", SERVER_ADDRESS, SERVER_PORT);

    if (send(client_socket, message, strlen(message), 0) == -1) {
        error("send failed");
    }

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(client_socket, buffer, BUFFER_SIZE, 0) == -1) {
            error("recv failed");
        }
        printf("%s", buffer);
    }

    close(client_socket);
    return 0;
}