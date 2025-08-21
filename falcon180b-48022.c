//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define BUFF_SIZE 1024
#define MAX_CLIENTS 10
#define MAX_THREADS 20
#define THREAD_STACK_SIZE 8192
#define THREAD_PRIORITY 10
#define THREAD_AFFINITY 1
#define THREAD_JOINABLE 1

int clients[MAX_CLIENTS];
int num_clients = 0;
int num_threads = 0;
pthread_t threads[MAX_THREADS];

void *thread_function(void *arg) {
    int client_socket = *(int *) arg;
    char buffer[BUFF_SIZE];
    int bytes_received;

    while ((bytes_received = recv(client_socket, buffer, BUFF_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Client %d sent message: %s\n", client_socket, buffer);
    }

    close(client_socket);
    pthread_exit(0);
}

int main() {
    int server_socket, new_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFF_SIZE];
    int bytes_received;
    int opt = 1;
    int thread_id;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port 8080\n");

    while (1) {
        addr_size = sizeof(client_addr);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        for (thread_id = 0; thread_id < num_threads; thread_id++) {
            if (pthread_equal(threads[thread_id], 0)) {
                clients[num_clients] = new_socket;
                num_clients++;
                num_threads++;
                pthread_create(&threads[thread_id], NULL, thread_function, (void *)&clients[num_clients - 1]);
                break;
            }
        }
    }

    for (thread_id = 0; thread_id < num_threads; thread_id++) {
        pthread_join(threads[thread_id], NULL);
    }

    return 0;
}