//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int proxy_socket;
    int client_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char *server = "localhost";
    int port = 8080;
    int server_port = 80;
    int addrlen;
    char buffer[1024];
    int n;
    bool is_connected = false;

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        perror("socket");
        exit(1);
    }

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(port);
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(proxy_socket, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (true) {
        addrlen = sizeof(client_addr);
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (client_socket == -1) {
            perror("accept");
            exit(1);
        }

        if (is_connected) {
            close(client_socket);
        } else {
            is_connected = true;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(server_port);
        server_addr.sin_addr.s_addr = inet_addr(server);

        if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("connect");
            exit(1);
        }

        while (true) {
            n = recv(client_socket, buffer, sizeof(buffer), 0);
            if (n <= 0) {
                break;
            }

            send(client_socket, buffer, n, 0);
        }

        close(client_socket);
    }

    return 0;
}