//Falcon-180B DATASET v1.0 Category: Chat server ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1000
#define PORT 8080

int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;

char *message = "Welcome to the chat server! ";

void *handle_client(void *client_socket) {
    int client_id = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sockets[client_id], buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_sockets[client_id]);
            client_sockets[client_id] = -1;
            pthread_exit(NULL);
        }
        buffer[bytes_received] = '\0';
        printf("Client %d: %s\n", client_id, buffer);
        send(client_sockets[client_id], message, strlen(message), 0);
    }
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1;
    }
    pthread_t threads[MAX_CLIENTS];
    sem_t mutex;
    sem_init(&mutex, 0, 1);
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }
        if (num_clients >= MAX_CLIENTS) {
            close(client_socket);
            printf("Maximum number of clients reached\n");
            continue;
        }
        client_sockets[num_clients] = client_socket;
        printf("Client %d connected\n", num_clients);
        pthread_create(&threads[num_clients], NULL, handle_client, (void *)&num_clients);
        num_clients++;
    }
    close(server_socket);
    return 0;
}