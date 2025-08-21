//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (strcmp(buffer, "ON") == 0) {
            printf("Client %d turned the light ON\n", client_socket);
        } else if (strcmp(buffer, "OFF") == 0) {
            printf("Client %d turned the light OFF\n", client_socket);
        } else {
            printf("Invalid command from client %d\n", client_socket);
        }
    }

    close(client_socket);
    return NULL;
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Failed to create socket\n");
        return -1;
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to bind socket\n");
        return -1;
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Failed to listen on socket\n");
        return -1;
    }

    printf("Server is listening on port %d\n", SERVER_PORT);

    while (1) {
        if ((new_socket = accept(server_socket, (struct sockaddr *) &client_addr, (socklen_t*) &addrlen)) < 0) {
            printf("Failed to accept connection\n");
            continue;
        }

        client_sockets[num_clients] = new_socket;
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &new_socket);
    }

    return 0;
}