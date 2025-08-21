//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define HTTP_PORT 80
#define PROXY_PORT 8080

int main(int argc, char *argv[]) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char buffer[BUFFER_SIZE];

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PROXY_PORT);
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr));
    listen(proxy_socket, 5);

    while (1) {
        int addrlen = sizeof(client_addr);
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &addrlen);

        char host[1024];
        sprintf(host, "GET / HTTP/1.0\r\nHost: %s\r\n\r\n", inet_ntoa(client_addr.sin_addr));

        send(client_socket, host, strlen(host), 0);

        server_socket = socket(AF_INET, SOCK_STREAM, 0);

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(HTTP_PORT);
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

        while (1) {
            int bytes_received = recv(server_socket, buffer, BUFFER_SIZE, 0);

            if (bytes_received <= 0) {
                break;
            }

            send(client_socket, buffer, bytes_received, 0);
        }

        close(server_socket);
        close(client_socket);
    }

    return 0;
}