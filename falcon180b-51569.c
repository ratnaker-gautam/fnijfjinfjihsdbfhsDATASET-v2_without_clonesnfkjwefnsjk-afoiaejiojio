//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define SERVER_PORT 8080
#define MAX_DATA_SIZE 1024
#define MAX_CLIENTS 10

int main() {
    int server_socket = 0;
    int client_socket = 0;
    int opt = 1;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    char buffer[MAX_DATA_SIZE];
    int addr_size = sizeof(client_addr);
    int client_count = 0;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addr_size)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        client_count++;
        printf("Client %d connected\n", client_count);

        send(client_socket, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(client_socket, buffer, MAX_DATA_SIZE, 0) <= 0) {
                close(client_socket);
                printf("Client %d disconnected\n", client_count);
                client_count--;
                break;
            }

            printf("Client %d: %s", client_count, buffer);
        }
    }

    close(server_socket);
    return 0;
}