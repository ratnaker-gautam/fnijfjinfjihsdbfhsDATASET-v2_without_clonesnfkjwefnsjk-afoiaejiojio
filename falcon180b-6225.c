//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 8192
#define PROXY_PORT 8080
#define PROXY_SERVER "127.0.0.1"
#define PROXY_SERVER_PORT 3128

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        error_handling("socket failed");
    }

    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PROXY_PORT);
    proxy_addr.sin_addr.s_addr = inet_addr(PROXY_SERVER);

    if (connect(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        error_handling("connect failed");
    }

    printf("Proxy server connected successfully\n");

    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        error_handling("socket failed");
    }

    struct sockaddr_in client_addr;
    socklen_t client_addr_size = sizeof(client_addr);
    if (getsockname(proxy_socket, (struct sockaddr *)&client_addr, &client_addr_size) == -1) {
        error_handling("getsockname failed");
    }

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    char buffer[BUFFER_SIZE];
    while (1) {
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }

        send(proxy_socket, buffer, bytes_received, 0);

        int bytes_sent = recv(proxy_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_sent <= 0) {
            break;
        }

        send(client_socket, buffer, bytes_sent, 0);
    }

    close(proxy_socket);
    close(client_socket);

    return 0;
}