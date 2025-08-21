//Falcon-180B DATASET v1.0 Category: Networking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SERVER_PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFFER_SIZE];
    int client_count = 0;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Failed to create socket.\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Failed to bind socket.\n");
        exit(1);
    }

    if (listen(server_socket, BACKLOG) == -1) {
        printf("Failed to listen on socket.\n");
        exit(1);
    }

    while (1) {
        addr_size = sizeof(client_addr);
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (new_socket == -1) {
            printf("Failed to accept connection.\n");
            exit(1);
        }

        printf("Client %d connected.\n", ++client_count);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(new_socket, buffer, BUFFER_SIZE, 0) == 0) {
                printf("Client %d disconnected.\n", client_count);
                close(new_socket);
                break;
            }

            printf("Client %d sent: %s\n", client_count, buffer);

            send(new_socket, buffer, strlen(buffer), 0);
        }
    }

    close(server_socket);
    return 0;
}