//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_LENGTH 4096
#define PROXY_PORT 8080

int main(int argc, char *argv[]) {
    int proxy_socket = 0, client_socket = 0, client_address_size = 0;
    struct sockaddr_in proxy_addr, client_addr;
    char buffer[MAX_REQUEST_LENGTH];
    int num_clients = 0;
    int client_sockets[MAX_CLIENTS];

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PROXY_PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(proxy_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Proxy server started on port %d\n", PROXY_PORT);

    while (1) {
        client_address_size = sizeof(client_addr);
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &client_address_size);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        if (num_clients >= MAX_CLIENTS) {
            send(client_socket, "Proxy server is full\n", strlen("Proxy server is full\n"), 0);
            close(client_socket);
            continue;
        }

        client_sockets[num_clients] = client_socket;
        num_clients++;

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, MAX_REQUEST_LENGTH);
            int bytes_received = recv(client_socket, buffer, MAX_REQUEST_LENGTH, 0);

            if (bytes_received <= 0) {
                break;
            }

            send(proxy_socket, buffer, bytes_received, 0);
        }

        close(client_socket);
        printf("Client disconnected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    }

    return 0;
}