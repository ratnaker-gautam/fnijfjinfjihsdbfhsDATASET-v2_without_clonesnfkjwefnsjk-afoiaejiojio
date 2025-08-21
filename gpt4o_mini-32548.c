//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Function prototypes
void *handle_client(void *client_socket);
void broadcast_message(const char *message, int sender_socket);
void cleanup(int socket);

int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int main() {
    int server_socket, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accepting a new connection
        if ((new_socket = accept(server_socket, (struct sockaddr *)&address, &addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Adding the new socket to the client list
        pthread_mutex_lock(&mutex);
        if (client_count >= MAX_CLIENTS) {
            printf("Max clients reached, rejecting connection %d\n", new_socket);
            close(new_socket);
        } else {
            client_sockets[client_count++] = new_socket;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)new_socket);
            printf("Client %d connected\n", new_socket);
        }
        pthread_mutex_unlock(&mutex);
    }

    return 0;
}

void *handle_client(void *client_socket) {
    int socket = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE] = {0};
    int bytes_read;

    while ((bytes_read = read(socket, buffer, BUFFER_SIZE)) > 0) {
        buffer[bytes_read] = '\0';  // Null-terminate the incoming message
        printf("Received message from client %d: %s", socket, buffer);
        broadcast_message(buffer, socket);
    }
    
    cleanup(socket);
    return NULL;
}

void broadcast_message(const char *message, int sender_socket) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != sender_socket) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&mutex);
}

void cleanup(int socket) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == socket) {
            close(socket);
            client_sockets[i] = client_sockets[--client_count];  // Remove the socket
            printf("Client %d disconnected\n", socket);
            break;
        }
    }
    pthread_mutex_unlock(&mutex);
}