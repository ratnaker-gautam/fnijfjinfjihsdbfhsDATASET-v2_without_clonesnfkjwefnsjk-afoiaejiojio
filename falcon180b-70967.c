//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Socket descriptor for the server
int server_socket;

// Array to hold client sockets
int client_sockets[MAX_CLIENTS];

// Number of connected clients
int num_clients;

// Mutex for locking access to shared resources
pthread_mutex_t lock;

void broadcast_message(char *message) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < num_clients; i++) {
        send(client_sockets[i], message, strlen(message), 0);
    }
    pthread_mutex_unlock(&lock);
}

void *listen_for_clients(void *arg) {
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(server_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        char *message = strtok(buffer, "\n");
        if (message!= NULL) {
            broadcast_message(message);
        }
    }
    return NULL;
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, listen_for_clients, NULL);

    while (1) {
        int new_socket = accept(server_socket, NULL, NULL);
        if (new_socket!= -1) {
            pthread_mutex_lock(&lock);
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == -1) {
                    client_sockets[i] = new_socket;
                    num_clients++;
                    break;
                }
            }
            pthread_mutex_unlock(&lock);
        }
    }

    close(server_socket);
    return 0;
}