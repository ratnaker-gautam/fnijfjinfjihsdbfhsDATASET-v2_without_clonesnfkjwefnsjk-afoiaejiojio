//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int client_count = 0;

void *handle_client(void *socket_desc);

int main(int argc, int *argv) {
    int opt = 1;
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(master_socket, BACKLOG);

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        int client_socket = accept(master_socket, NULL, NULL);
        if (client_count == MAX_CLIENTS) {
            send(client_socket, "Server is full. Please try again later.\n", strlen("Server is full. Please try again later.\n"), 0);
            close(client_socket);
        } else {
            clients[client_count] = client_socket;
            client_count++;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *)clients[client_count - 1]);
        }
    }

    return 0;
}

void *handle_client(void *socket_desc) {
    int client_socket = *(int *)socket_desc;
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Client %d sent: %s\n", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }
    close(client_socket);
    return NULL;
}