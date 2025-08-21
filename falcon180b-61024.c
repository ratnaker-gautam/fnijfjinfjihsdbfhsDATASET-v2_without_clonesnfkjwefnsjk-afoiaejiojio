//Falcon-180B DATASET v1.0 Category: Networking ; Style: invasive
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

void *handle_client(void *client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(*((int *) client_socket), buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Client %d: %s\n", *(int *) client_socket, buffer);
        for (int i = 0; i < num_clients; i++) {
            if (i!= *(int *) client_socket) {
                send(*((int *) client_socket), buffer, strlen(buffer), 0);
            }
        }
    }

    close(*((int *) client_socket));
    num_clients--;
}

int main() {
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = 0;
    }

    printf("Server listening on port %d\n", PORT);

    while (num_clients < MAX_CLIENTS) {
        socklen_t client_size = sizeof(client_sockets[num_clients]);
        int new_socket = accept(server_socket, (struct sockaddr *) &client_sockets[num_clients], &client_size);

        if (new_socket == -1) {
            printf("Error accepting connection\n");
        } else {
            num_clients++;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, &client_sockets[num_clients - 1]);
        }
    }

    return 0;
}