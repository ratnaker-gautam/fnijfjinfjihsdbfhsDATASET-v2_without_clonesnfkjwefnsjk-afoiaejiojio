//Falcon-180B DATASET v1.0 Category: Chat server ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int client_count = 0;

void *handle_client(void *client_socket) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_socket);
            pthread_exit(NULL);
        }
        send(client_socket, buffer, strlen(buffer), 0);
    }
}

int create_socket() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }
    return sock;
}

void bind_socket(int sock, struct sockaddr_in *addr) {
    if (bind(sock, (struct sockaddr *)addr, sizeof(struct sockaddr_in)) == -1) {
        perror("bind");
        exit(1);
    }
}

void listen_socket(int sock) {
    if (listen(sock, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }
}

void accept_connection(int sock) {
    struct sockaddr_in client_addr;
    socklen_t addr_size = sizeof(client_addr);
    int client_socket = accept(sock, (struct sockaddr *)&client_addr, &addr_size);
    if (client_socket == -1) {
        perror("accept");
        exit(1);
    }
    client_sockets[client_count++] = client_socket;
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, handle_client, (void *)client_socket);
}

int main() {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(3000);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    server_socket = create_socket();
    bind_socket(server_socket, &server_addr);
    listen_socket(server_socket);

    while (1) {
        accept_connection(server_socket);
    }

    return 0;
}