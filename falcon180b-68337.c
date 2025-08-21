//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int proxy_socket, client_socket, server_socket;
    struct sockaddr_in proxy_addr, client_addr, server_addr;
    char buffer[BUFFER_SIZE];

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (proxy_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(8080);
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(proxy_socket, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(80);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        server_socket = socket(AF_INET, SOCK_STREAM, 0);

        if (server_socket == -1) {
            printf("Error creating socket\n");
            close(client_socket);
            continue;
        }

        if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            printf("Error connecting to server\n");
            close(client_socket);
            close(server_socket);
            continue;
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Error receiving data from client\n");
                close(client_socket);
                close(server_socket);
                break;
            }

            if (send(server_socket, buffer, strlen(buffer), 0) <= 0) {
                printf("Error sending data to server\n");
                close(client_socket);
                close(server_socket);
                break;
            }

            if (recv(server_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Error receiving data from server\n");
                close(client_socket);
                close(server_socket);
                break;
            }

            if (send(client_socket, buffer, strlen(buffer), 0) <= 0) {
                printf("Error sending data to client\n");
                close(client_socket);
                close(server_socket);
                break;
            }
        }

        close(client_socket);
        close(server_socket);
    }

    close(proxy_socket);
    return 0;
}