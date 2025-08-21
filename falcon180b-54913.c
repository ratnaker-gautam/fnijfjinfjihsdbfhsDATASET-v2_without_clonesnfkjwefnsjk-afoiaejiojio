//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char buffer[BUF_SIZE];
    int bytes_received, bytes_sent;

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(8080);
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr));
    listen(proxy_socket, 5);

    while (1) {
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));

        server_socket = socket(AF_INET, SOCK_STREAM, 0);

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(80);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

        while (1) {
            bytes_received = recv(client_socket, buffer, BUF_SIZE, 0);

            if (bytes_received <= 0) {
                break;
            }

            bytes_sent = send(server_socket, buffer, bytes_received, 0);

            if (bytes_sent <= 0) {
                break;
            }
        }

        close(client_socket);
        close(server_socket);
    }

    close(proxy_socket);

    return 0;
}