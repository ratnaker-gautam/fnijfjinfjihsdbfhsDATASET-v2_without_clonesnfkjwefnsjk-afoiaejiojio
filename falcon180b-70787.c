//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char buffer[BUF_SIZE];
    int addrlen;
    int bytes_received;

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(8080);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(proxy_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(80);
        inet_pton(AF_INET, "www.example.com", &server_addr.sin_addr);

        if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("connect");
            close(client_socket);
            continue;
        }

        while (1) {
            memset(buffer, 0, BUF_SIZE);
            bytes_received = recv(client_socket, buffer, BUF_SIZE, 0);
            if (bytes_received <= 0) {
                break;
            }

            send(server_socket, buffer, bytes_received, 0);

            memset(buffer, 0, BUF_SIZE);
            bytes_received = recv(server_socket, buffer, BUF_SIZE, 0);
            if (bytes_received <= 0) {
                break;
            }

            send(client_socket, buffer, bytes_received, 0);
        }

        close(client_socket);
        close(server_socket);
    }

    close(proxy_socket);
    return 0;
}