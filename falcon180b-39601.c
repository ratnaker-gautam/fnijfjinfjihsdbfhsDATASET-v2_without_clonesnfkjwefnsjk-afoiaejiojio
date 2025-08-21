//Falcon-180B DATASET v1.0 Category: Educational ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define MAX_CLIENTS 10
#define PORT 5000
#define BACKLOG 5
#define BUFFER_SIZE 1024

int g_server_socket;
int g_client_sockets[MAX_CLIENTS];
int g_num_clients;

void* handle_client(void* arg) {
    int client_socket = *(int*)arg;
    char buffer[BUFFER_SIZE];
    while (TRUE) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Client %d disconnected\n", client_socket);
            close(client_socket);
            pthread_exit(NULL);
        }
        printf("Client %d sent: %s\n", client_socket, buffer);
        for (int i = 0; i < g_num_clients; i++) {
            if (g_client_sockets[i]!= client_socket) {
                send(g_client_sockets[i], buffer, strlen(buffer), 0);
            }
        }
    }
}

int main() {
    int opt = TRUE;
    setsockopt(g_server_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    pthread_t threads[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) {
        pthread_create(&threads[i], NULL, handle_client, (void*)&g_client_sockets[i]);
    }

    char buffer[BUFFER_SIZE];
    while (TRUE) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(g_server_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Server disconnected\n");
            break;
        }
        printf("Server received: %s\n", buffer);
        for (int i = 0; i < g_num_clients; i++) {
            send(g_client_sockets[i], buffer, strlen(buffer), 0);
        }
    }

    for (int i = 0; i < MAX_CLIENTS; i++) {
        pthread_join(threads[i], NULL);
    }

    close(g_server_socket);
    return 0;
}