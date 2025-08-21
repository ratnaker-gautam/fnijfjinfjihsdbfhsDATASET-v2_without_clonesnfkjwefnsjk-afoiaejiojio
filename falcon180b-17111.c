//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

void handle_client(int client_socket, int server_socket);

int main(int argc, char *argv[]) {
    int server_socket, client_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(server_socket, 5) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Proxy server started on port 8080\n");

    while (1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        handle_client(client_socket, server_socket);
        close(client_socket);
    }

    return 0;
}

void handle_client(int client_socket, int server_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read, bytes_written;

    while (1) {
        bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_read <= 0) {
            printf("Client disconnected\n");
            break;
        }

        send(server_socket, buffer, bytes_read, 0);

        bytes_written = recv(server_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_written <= 0) {
            printf("Server disconnected\n");
            break;
        }

        send(client_socket, buffer, bytes_written, 0);
    }
}