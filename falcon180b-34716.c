//Falcon-180B DATASET v1.0 Category: Networking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *socket_desc) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(*((int *) socket_desc), buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Client %d: %s\n", *((int *) socket_desc), buffer);

        for (int i = 0; i < num_clients; i++) {
            if (client_sockets[i]!= *((int *) socket_desc)) {
                send(client_sockets[i], buffer, strlen(buffer), 0);
            }
        }
    }

    close(*((int *) socket_desc));

    pthread_exit(NULL);
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = 0;
    }

    while (1) {
        struct sockaddr_in address;
        socklen_t addr_size = sizeof(address);
        int new_socket = accept(server_socket, (struct sockaddr *) &address, &addr_size);

        if (num_clients >= MAX_CLIENTS) {
            send(new_socket, "Server is full!\n", strlen("Server is full!\n"), 0);
            close(new_socket);
            continue;
        }

        client_sockets[num_clients] = new_socket;
        num_clients++;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &new_socket);
    }

    return 0;
}