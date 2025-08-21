//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Ken Thompson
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
        printf("Error creating socket.\n");
        exit(1);
    }

    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(8080);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        printf("Error binding socket.\n");
        exit(1);
    }

    if (listen(proxy_socket, 5) == -1) {
        printf("Error listening on socket.\n");
        exit(1);
    }

    while (1) {
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (client_socket == -1) {
            printf("Error accepting connection.\n");
            continue;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(80);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket == -1) {
            printf("Error creating socket.\n");
            exit(1);
        }

        if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            printf("Error connecting to server.\n");
            exit(1);
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            ssize_t bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received == 0) {
                printf("Client disconnected.\n");
                break;
            }

            ssize_t bytes_sent = send(server_socket, buffer, bytes_received, 0);
            if (bytes_sent == -1) {
                printf("Error sending data.\n");
                break;
            }

            ssize_t bytes_received_server = recv(server_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received_server == -1) {
                printf("Error receiving data from server.\n");
                break;
            }

            ssize_t bytes_sent_client = send(client_socket, buffer, bytes_received_server, 0);
            if (bytes_sent_client == -1) {
                printf("Error sending data to client.\n");
                break;
            }
        }

        close(client_socket);
        close(server_socket);
    }

    close(proxy_socket);
    return 0;
}