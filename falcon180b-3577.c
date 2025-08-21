//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 4096
#define LISTEN_PORT 8080
#define SERVER_ADDR "127.0.0.1"
#define SERVER_PORT 80

int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[MAX_REQUEST_SIZE];
    int bytes_received;

    while ((bytes_received = recv(client_socket, buffer, MAX_REQUEST_SIZE, 0)) > 0) {
        send(client_socket, buffer, bytes_received, 0);
    }

    close(client_socket);
    num_clients--;
}

int main() {
    int listen_socket, client_socket;
    int opt = 1;
    struct sockaddr_in server_addr, client_addr;

    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Failed to create socket\n");
        return 1;
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Failed to set socket option\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    if (bind(listen_socket, (struct sockaddr *) &server_addr, sizeof(server_addr))) {
        printf("Failed to bind socket\n");
        return 1;
    }

    if (listen(listen_socket, MAX_CLIENTS)) {
        printf("Failed to listen on socket\n");
        return 1;
    }

    printf("Proxy server started on port %d\n", LISTEN_PORT);

    while (num_clients < MAX_CLIENTS) {
        socklen_t addr_size;
        if ((client_socket = accept(listen_socket, (struct sockaddr *) &client_addr, &addr_size)) == -1) {
            printf("Failed to accept connection\n");
            continue;
        }

        client_sockets[num_clients] = client_socket;
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
    }

    close(listen_socket);
    return 0;
}