//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc, char **argv) {
    int listening_socket, client_socket;
    char buffer[BUF_SIZE];
    struct sockaddr_in server_addr, client_addr;

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == -1) {
        error_handling("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listening_socket, 5) < 0) {
        error_handling("listen failed");
    }

    while (1) {
        client_socket = accept(listening_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));

        if (client_socket < 0) {
            error_handling("accept failed");
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUF_SIZE);

            int bytes_received = recv(client_socket, buffer, BUF_SIZE, 0);

            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            send(client_socket, buffer, bytes_received, 0);
        }
    }

    close(listening_socket);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}