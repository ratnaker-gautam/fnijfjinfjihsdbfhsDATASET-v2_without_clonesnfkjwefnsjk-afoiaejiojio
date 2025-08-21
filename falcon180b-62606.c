//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>
#include <signal.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define MAX_DATA 100
#define PORT "12345"
#define SERVER_ADDRESS "127.0.0.1"

int clients[MAX_CLIENTS];
int num_clients = 0;

void *handle_client(void *client_socket) {
    char buffer[MAX_DATA];
    while (1) {
        memset(buffer, 0, MAX_DATA);
        int bytes_received = recv(client_socket, buffer, MAX_DATA, 0);
        if (bytes_received <= 0) {
            close(client_socket);
            return NULL;
        }
        printf("Client %d sent: %s\n", client_socket, buffer);
    }
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDRESS);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    printf("Server is listening on port %s...\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            printf("Error accepting client\n");
            continue;
        }
        printf("Client %d connected\n", client_socket);
        clients[num_clients] = client_socket;
        num_clients++;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)client_socket);
    }

    return 0;
}