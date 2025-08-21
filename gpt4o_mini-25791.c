//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void *handle_client(void *arg);
void broadcast_message(const char *message, int sender_sock);
void error(const char *message);

int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t client_count_mutex;

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Initialize mutex for client count access
    pthread_mutex_init(&client_count_mutex, NULL);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Socket creation failed");
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("Setsockopt failed");
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Bind failed");
    }

    // Listen
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        error("Listen failed");
    }

    printf("Chat server started on port %d...\n", PORT);

    while (1) {
        // Accept new connections
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (new_socket < 0) {
            error("Accept failed");
        }

        // Lock the client count mutex
        pthread_mutex_lock(&client_count_mutex);
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = new_socket;
            pthread_t client_thread;
            pthread_create(&client_thread, NULL, handle_client, (void *)&new_socket);
        } else {
            printf("Maximum clients reached. Connection refused.\n");
            close(new_socket);
        }
        // Unlock the client count mutex
        pthread_mutex_unlock(&client_count_mutex);
    }

    // Clean up
    close(server_socket);
    pthread_mutex_destroy(&client_count_mutex);
    return 0;
}

void *handle_client(void *arg) {
    int client_sock = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the message
        broadcast_message(buffer, client_sock);
    }

    close(client_sock);
    return NULL;
}

void broadcast_message(const char *message, int sender_sock) {
    pthread_mutex_lock(&client_count_mutex);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != sender_sock) {
            write(client_sockets[i], message, strlen(message));
        }
    }
    pthread_mutex_unlock(&client_count_mutex);
}

void error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}