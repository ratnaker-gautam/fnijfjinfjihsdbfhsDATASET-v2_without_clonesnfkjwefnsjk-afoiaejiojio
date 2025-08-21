//Falcon-180B DATASET v1.0 Category: Educational ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Global variables
int g_server_socket;
int g_client_sockets[MAX_CLIENTS];
pthread_t g_client_threads[MAX_CLIENTS];
char g_buffer[BUFFER_SIZE];

void *handle_client(void *socket_desc) {
    int client_socket = *(int *) socket_desc;
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &((struct sockaddr_in *)g_client_sockets[client_socket])->sin_addr, client_ip, INET_ADDRSTRLEN);
    printf("New client connected: %s:%d\n", client_ip, ntohs(((struct sockaddr_in *)g_client_sockets[client_socket])->sin_port));

    while (1) {
        memset(g_buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, g_buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Received message from client %d: %s\n", client_socket, g_buffer);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (i!= client_socket && g_client_sockets[i]!= -1) {
                send(g_client_sockets[i], g_buffer, strlen(g_buffer), 0);
            }
        }
    }

    close(client_socket);
    printf("Client disconnected: %d\n", client_socket);
    return NULL;
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(server_socket, 3) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Server started on port 8080\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_size = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_size);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (g_client_sockets[i] == -1) {
                g_client_sockets[i] = client_socket;
                pthread_create(&g_client_threads[i], NULL, handle_client, (void *)&client_socket);
                break;
            }
        }
    }

    return 0;
}