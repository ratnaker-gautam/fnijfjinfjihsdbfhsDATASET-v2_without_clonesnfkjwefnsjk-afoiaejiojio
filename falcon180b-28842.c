//Falcon-180B DATASET v1.0 Category: Networking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024

int clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;
    char request[MAX_REQUEST_SIZE];
    memset(request, 0, sizeof(request));

    while (1) {
        int bytes_received = recv(client_socket, request, MAX_REQUEST_SIZE, 0);
        if (bytes_received <= 0) {
            close(client_socket);
            break;
        }

        printf("Client %d requested: %s\n", client_socket, request);

        // Handle the request here

        memset(request, 0, sizeof(request));
    }

    close(client_socket);
    return NULL;
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket.\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket.\n");
        return 1;
    }

    if (listen(server_socket, 10) == -1) {
        printf("Error listening on socket.\n");
        return 1;
    }

    printf("Server started on port 8080\n");

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket!= -1) {
            int i;
            for (i = 0; i < num_clients; i++) {
                if (clients[i] == 0) {
                    clients[i] = client_socket;
                    num_clients++;
                    pthread_create(&clients[i], NULL, handle_client, (void *) &client_socket);
                    break;
                }
            }
        }
    }

    close(server_socket);
    return 0;
}