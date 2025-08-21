//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 5
#define MAX_REQUEST_SIZE 1024
#define RESPONSE_HEADER "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n"

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);
    char buffer[MAX_REQUEST_SIZE];
    char response[MAX_REQUEST_SIZE];
    int response_length;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        error_handling("socket failed");
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)) == -1) {
        error_handling("setsockopt");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        error_handling("listen");
    }

    while (TRUE) {
        memset(buffer, 0, MAX_REQUEST_SIZE);
        memset(response, 0, MAX_REQUEST_SIZE);

        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket == -1) {
            error_handling("accept");
        }

        while (TRUE) {
            response_length = recv(client_socket, buffer, MAX_REQUEST_SIZE, 0);

            if (response_length <= 0) {
                break;
            }

            response_length = sprintf(response, RESPONSE_HEADER, response_length);

            send(client_socket, response, strlen(response), 0);
        }

        close(client_socket);
    }

    close(listen_socket);

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}