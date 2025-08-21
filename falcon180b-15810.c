//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

int g_server_socket;
int g_client_sockets[MAX_CONNECTIONS];
int g_num_connections;
pthread_mutex_t g_mutex;

void *handle_client(void *param);
void broadcast_message(int sender_socket, char *message);

int main() {
    int opt = TRUE;
    setsockopt(g_server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        g_client_sockets[i] = -1;
    }

    g_num_connections = 0;

    pthread_mutex_init(&g_mutex, NULL);

    while (TRUE) {
        int client_socket = accept(g_server_socket, NULL, NULL);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        pthread_mutex_lock(&g_mutex);

        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (g_client_sockets[i] == -1) {
                g_client_sockets[i] = client_socket;
                g_num_connections++;
                break;
            }
        }

        pthread_mutex_unlock(&g_mutex);

        if (g_num_connections == MAX_CONNECTIONS) {
            printf("Maximum number of connections reached\n");
            close(client_socket);
            continue;
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)client_socket);
    }

    return 0;
}

void *handle_client(void *param) {
    int client_socket = *(int *)param;

    char buffer[BUFFER_SIZE];

    while (TRUE) {
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        buffer[bytes_received] = '\0';

        printf("Client %d sent message: %s\n", client_socket, buffer);

        broadcast_message(client_socket, buffer);
    }

    close(client_socket);

    pthread_mutex_lock(&g_mutex);
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (g_client_sockets[i] == client_socket) {
            g_client_sockets[i] = -1;
            g_num_connections--;
            break;
        }
    }
    pthread_mutex_unlock(&g_mutex);

    return NULL;
}

void broadcast_message(int sender_socket, char *message) {
    pthread_mutex_lock(&g_mutex);

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (g_client_sockets[i]!= -1 && g_client_sockets[i]!= sender_socket) {
            send(g_client_sockets[i], message, strlen(message), 0);
        }
    }

    pthread_mutex_unlock(&g_mutex);
}