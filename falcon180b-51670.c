//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>

#define BUFFER_SIZE 8192

int main(int argc, char *argv[]) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char buffer[BUFFER_SIZE];

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (proxy_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(8080);
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(proxy_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));

        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(80);
        inet_pton(AF_INET, "http://www.example.com", &server_addr.sin_addr);

        server_socket = socket(AF_INET, SOCK_STREAM, 0);

        if (server_socket == -1) {
            perror("socket");
            exit(EXIT_FAILURE);
        }

        if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("connect");
            exit(EXIT_FAILURE);
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_socket, buffer, BUFFER_SIZE, 0) == 0) {
                break;
            }

            if (send(server_socket, buffer, strlen(buffer), 0) == -1) {
                perror("send");
                exit(EXIT_FAILURE);
            }

            if (recv(server_socket, buffer, BUFFER_SIZE, 0) == 0) {
                break;
            }

            if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
                perror("send");
                exit(EXIT_FAILURE);
            }
        }

        close(client_socket);
        close(server_socket);
    }

    return 0;
}