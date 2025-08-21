//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int g_master_socket;
int g_client_socket[10];
int g_num_clients = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUF_SIZE];
    while (1) {
        memset(buffer, 0, BUF_SIZE);
        int bytes_received = recv(client_socket, buffer, BUF_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Client %d sent message: %s\n", client_socket, buffer);
        for (int i = 0; i < g_num_clients; i++) {
            if (i!= client_socket) {
                send(g_client_socket[i], buffer, strlen(buffer), 0);
            }
        }
    }
    close(client_socket);
    return NULL;
}

int main() {
    int opt = 1;
    setsockopt(g_master_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    for (int i = 0; i < BACKLOG; i++) {
        g_client_socket[i] = -1;
    }

    while (1) {
        int client_socket = accept(g_master_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection: %s\n", strerror(errno));
            continue;
        }
        for (int i = 0; i < BACKLOG; i++) {
            if (g_client_socket[i] == -1) {
                g_client_socket[i] = client_socket;
                printf("Client %d connected\n", client_socket);
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
                g_num_clients++;
                break;
            }
        }
    }

    return 0;
}