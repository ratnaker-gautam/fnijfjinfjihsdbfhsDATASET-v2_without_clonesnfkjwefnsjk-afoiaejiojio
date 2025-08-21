//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>
#include <semaphore.h>

#define MAX_CLIENTS 10
#define PORT 5000
#define BACKLOG 10
#define BUF_SIZE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;
int master_socket;
int opt = 1;
struct sockaddr_in server_addr;
struct sockaddr_in client_addr;
int addrlen = sizeof(client_addr);
int thread_id[MAX_CLIENTS];

sem_t mutex;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUF_SIZE];
    int bytes_received;

    while ((bytes_received = recv(client_socket, buffer, BUF_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Client %d sent message: %s\n", client_socket, buffer);
    }

    close(client_socket);
    sem_post(&mutex);
    return NULL;
}

void accept_client() {
    int client_socket;

    while (1) {
        sem_wait(&mutex);

        if (num_clients >= MAX_CLIENTS) {
            sem_post(&mutex);
            break;
        }

        if ((client_socket = accept(master_socket, (struct sockaddr *) &client_addr, (socklen_t *) &addrlen)) < 0) {
            printf("Error accepting client\n");
            exit(1);
        }

        clients[num_clients++] = client_socket;
        printf("Client %d connected\n", client_socket);

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
    }
}

int main() {
    int i;

    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(master_socket, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        clients[i] = -1;
    }

    sem_init(&mutex, 0, 1);

    while (1) {
        accept_client();
    }

    return 0;
}