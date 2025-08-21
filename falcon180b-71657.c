//Falcon-180B DATASET v1.0 Category: Chat server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;
int master_socket;

void *thread_func(void *arg) {
    int client_socket = *((int *) arg);
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received > 0) {
            send(master_socket, buffer, bytes_received, 0);
        } else {
            break;
        }
    }

    close(client_socket);
    return NULL;
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    master_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (master_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(master_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(master_socket, 3) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port 8080\n");

    while (1) {
        new_socket = accept(master_socket, (struct sockaddr *) &client_addr, &addrlen);

        if (new_socket!= -1) {
            clients[num_clients] = new_socket;
            num_clients++;

            pthread_t thread_id;
            pthread_create(&thread_id, NULL, thread_func, (void *) &new_socket);
        }
    }

    return 0;
}