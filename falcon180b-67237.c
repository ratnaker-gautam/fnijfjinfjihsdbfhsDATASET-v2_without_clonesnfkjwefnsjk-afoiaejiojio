//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 4096

void error_handling(char* message);

int main(int argc, char **argv) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char buffer[BUFFER_SIZE];
    int opt = 1;
    int addrlen;

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (proxy_socket == -1) {
        error_handling("socket failed");
        exit(1);
    }

    if (setsockopt(proxy_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error_handling("setsockopt");
        exit(1);
    }

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(8080);

    if (bind(proxy_socket, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) == -1) {
        error_handling("bind failed");
        exit(1);
    }

    if (listen(proxy_socket, 5) == -1) {
        error_handling("listen");
        exit(1);
    }

    while (1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(proxy_socket, (struct sockaddr*)&client_addr, &addrlen);

        if (client_socket == -1) {
            error_handling("accept");
            exit(1);
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        server_addr.sin_port = htons(80);

        if (connect(client_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
            error_handling("connect");
            exit(1);
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            if ((recv(client_socket, buffer, BUFFER_SIZE, 0)) <= 0) {
                error_handling("recv");
                exit(1);
            }

            if (send(server_socket, buffer, strlen(buffer), 0) == -1) {
                error_handling("send");
                exit(1);
            }

            if ((recv(server_socket, buffer, BUFFER_SIZE, 0)) <= 0) {
                error_handling("recv");
                exit(1);
            }

            if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
                error_handling("send");
                exit(1);
            }
        }
    }

    return 0;
}

void error_handling(char* message) {
    perror(message);
    exit(1);
}