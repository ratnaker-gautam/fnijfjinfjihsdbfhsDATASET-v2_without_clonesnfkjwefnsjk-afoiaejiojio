//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>
#include <semaphore.h>
#include <errno.h>

#define MAX_CLIENTS 10
#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int server_socket = -1;
int client_sockets[MAX_CLIENTS] = {-1};
int num_clients = 0;

sem_t mutex;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;

    char buffer[MAX_DATA_SIZE];
    while (1) {
        memset(buffer, 0, MAX_DATA_SIZE);
        int bytes_received = recv(client_socket, buffer, MAX_DATA_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        printf("Client %d sent: %s\n", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }

    close(client_socket);
    num_clients--;

    sem_post(&mutex);
    pthread_exit(0);
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1;
    }

    sem_init(&mutex, 0, num_clients);

    while (1) {
        sem_wait(&mutex);

        int client_socket = accept(server_socket, NULL, NULL);

        if (client_socket!= -1) {
            printf("Client %d connected\n", client_socket);

            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == -1) {
                    client_sockets[i] = client_socket;
                    num_clients++;
                    break;
                }
            }

            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
        }
    }

    close(server_socket);
    return 0;
}