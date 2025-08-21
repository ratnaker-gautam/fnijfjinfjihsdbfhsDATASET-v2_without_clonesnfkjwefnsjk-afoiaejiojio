//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int read_size;

    // Add client to the list
    pthread_mutex_lock(&clients_mutex);
    client_sockets[client_count++] = client_socket;
    pthread_mutex_unlock(&clients_mutex);

    // Notify other clients
    snprintf(buffer, sizeof(buffer), "Client %d has joined the chat!\n", client_socket);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != client_socket) {
            write(client_sockets[i], buffer, strlen(buffer));
        }
    }

    // Listen and broadcast messages from the client
    while ((read_size = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[read_size] = '\0';
        printf("Client %d: %s", client_socket, buffer);
        
        // Broadcast message to other clients
        snprintf(buffer, sizeof(buffer), "Client %d: %s", client_socket, buffer);
        for (int i = 0; i < client_count; i++) {
            if (client_sockets[i] != client_socket) {
                write(client_sockets[i], buffer, strlen(buffer));
            }
        }
    }

    // Client disconnected
    printf("Client %d disconnected.\n", client_socket);
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == client_socket) {
            client_sockets[i] = client_sockets[client_count - 1];
            client_count--;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
    close(client_socket);
    return 0;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    pthread_t tid;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    // Accept clients and spawn threads
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected: %d\n", client_socket);
        if (pthread_create(&tid, NULL, handle_client, (void *)&client_socket) != 0) {
            perror("Thread creation failed");
            close(client_socket);
        }
    }

    // Cleanup
    close(server_socket);
    return 0;
}