//Falcon-180B DATASET v1.0 Category: Chat server ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define MAX_MESSAGE_SIZE 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;
int client_count = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char message[MAX_MESSAGE_SIZE];

    while (1) {
        memset(message, 0, MAX_MESSAGE_SIZE);
        recv(client_socket, message, MAX_MESSAGE_SIZE, 0);
        send(client_socket, message, strlen(message), 0);
    }

    close(client_socket);
    return NULL;
}

int main() {
    int opt = 1;
    int client_socket;
    struct sockaddr_in server_addr, client_addr;

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addr_size);

        if (num_clients >= MAX_CLIENTS) {
            send(client_socket, "Server is full. Please try again later.\n", 46, 0);
            close(client_socket);
        } else {
            client_sockets[num_clients] = client_socket;
            num_clients++;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
        }
    }

    return 0;
}