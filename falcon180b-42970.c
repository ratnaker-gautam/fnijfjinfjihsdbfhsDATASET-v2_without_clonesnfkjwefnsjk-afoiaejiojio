//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients;
pthread_mutex_t lock;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Client %d sent: %s\n", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }

    close(client_socket);
    return NULL;
}

void accept_connections() {
    while (1) {
        pthread_mutex_lock(&lock);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                client_sockets[i] = accept(server_socket, NULL, NULL);
                printf("Client %d connected\n", i+1);
                num_clients++;
                pthread_t thread_id;
                pthread_create(&thread_id, NULL, handle_client, (void *) &client_sockets[i]);
                break;
            }
        }
        pthread_mutex_unlock(&lock);
        usleep(100);
    }
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    pthread_mutex_init(&lock, NULL);

    while (1) {
        printf("Server listening on port %d\n", PORT);
        listen(server_socket, 3);
        accept_connections();
    }

    return 0;
}