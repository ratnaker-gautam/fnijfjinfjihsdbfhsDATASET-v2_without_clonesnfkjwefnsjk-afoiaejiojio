//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int client_count = 0;

void broadcast(int sender_socket, char* message) {
    for (int i = 0; i < client_count; i++) {
        send(clients[i], message, strlen(message), 0);
    }
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        broadcast(client_socket, buffer);
    }
    close(client_socket);
}

void* accept_connections(void* arg) {
    int server_socket = *(int*) arg;
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            continue;
        }
        if (client_count >= MAX_CLIENTS) {
            close(client_socket);
            continue;
        }
        clients[client_count++] = client_socket;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void*) client_socket);
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_socket, (struct sockaddr*) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }
    if (listen(server_socket, 10) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, accept_connections, (void*) &server_socket);
    while (1) {
        sleep(1);
    }
    return 0;
}