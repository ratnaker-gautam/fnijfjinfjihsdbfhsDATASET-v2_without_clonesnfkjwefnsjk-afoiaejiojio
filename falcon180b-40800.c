//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define PORT 8080
#define BACKLOG 10

int listen_socket;
int client_sockets[MAX_CLIENTS];
int client_count = 0;

void *accept_connections(void *arg) {
    while (1) {
        int new_socket = accept(listen_socket, NULL, NULL);
        if (new_socket == -1) {
            perror("accept");
            exit(1);
        }
        if (client_count >= MAX_CLIENTS) {
            close(new_socket);
            printf("Connection refused\n");
        } else {
            client_sockets[client_count++] = new_socket;
            printf("Connection accepted\n");
        }
    }
}

void *handle_client(void *arg) {
    char buffer[1024];
    while (1) {
        int bytes_received = recv(client_sockets[client_count - 1], buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            close(client_sockets[client_count - 1]);
            printf("Client disconnected\n");
            break;
        }
        buffer[bytes_received] = '\0';
        printf("Received message: %s\n", buffer);
    }
}

int main() {
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("socket");
        exit(1);
    }
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }
    if (listen(listen_socket, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }
    printf("Server started on port %d\n", PORT);
    pthread_t accept_thread;
    pthread_create(&accept_thread, NULL, accept_connections, NULL);
    pthread_join(accept_thread, NULL);
    return 0;
}