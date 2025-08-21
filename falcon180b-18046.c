//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: distributed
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

void *handle_client(void *socket_desc) {
    char buffer[BUFFER_SIZE];
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(socket_desc, buffer, BUFFER_SIZE, 0);
        if(bytes_received <= 0) {
            printf("Client disconnected\n");
            close(socket_desc);
            pthread_exit(0);
        }
        printf("Received message from client: %s\n", buffer);
    }
}

void broadcast_message(int sender_socket, char *message) {
    for(int i = 0; i < num_clients; i++) {
        if(clients[i]!= sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_socket, 3);

    printf("Server is listening on port 8000\n");

    while(1) {
        int client_socket = accept(server_socket, NULL, NULL);

        if(num_clients >= MAX_CLIENTS) {
            send(client_socket, "Server is full. Please try again later.", strlen("Server is full. Please try again later."), 0);
            close(client_socket);
        } else {
            clients[num_clients] = client_socket;
            num_clients++;

            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *)client_socket);
        }
    }

    return 0;
}