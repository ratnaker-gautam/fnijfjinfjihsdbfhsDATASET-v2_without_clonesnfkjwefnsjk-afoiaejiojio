//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024
#define PORT 8080

void error(const char* msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_socket;
    int client_socket;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    char buffer[MAX_LINE_SIZE];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        error("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error("bind failed");
    }

    if (listen(server_socket, 5) == -1) {
        error("listen failed");
    }

    while (1) {
        printf("Waiting for connection...\n");
        socklen_t addr_size = sizeof(struct sockaddr_in);
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size);
        if (client_socket == -1) {
            error("accept failed");
        }

        printf("Connection established with %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_LINE_SIZE);
            if (recv(client_socket, buffer, MAX_LINE_SIZE, 0) <= 0) {
                error("recv failed");
            }

            printf("Received: %s\n", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
                error("send failed");
            }
        }
    }

    return 0;
}