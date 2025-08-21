//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void *handle_client(void *arg);
void send_welcome_message(int client_socket);
void broadcast_message(char *message, int sender_socket);
void remove_client(int client_socket);

int clients[MAX_CLIENTS];
int client_count = 0;

pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

int main() {
    int server_socket, new_client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_len = sizeof(client_address);
    pthread_t tid;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Server socket created successfully.\n");

    // Prepare server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Socket bound to port %d.\n", PORT);

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        new_client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (new_client_socket < 0) {
            perror("Server accept failed");
            continue;
        }
        
        // Lock the clients mutex
        pthread_mutex_lock(&clients_mutex);
        
        // Check if we can accept more clients
        if (client_count < MAX_CLIENTS) {
            clients[client_count++] = new_client_socket;
            printf("Client connected, total clients: %d\n", client_count);
            send_welcome_message(new_client_socket);
            
            // Create a new thread for the client
            if (pthread_create(&tid, NULL, handle_client, (void *)&new_client_socket) != 0) {
                perror("Failed to create thread");
                continue;
            }
        } else {
            printf("Maximum clients reached. Connection refused.\n");
            close(new_client_socket);
        }
        
        // Unlock the mutex
        pthread_mutex_unlock(&clients_mutex);
    }

    close(server_socket);
    return 0;
}

void *handle_client(void *arg) {
    int client_socket = *((int *)arg);
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while (1) {
        // Receive message from client
        bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            printf("Client disconnected.\n");
            remove_client(client_socket);
            break;
        }

        // Null-terminate the received message
        buffer[bytes_received] = '\0';
        printf("Received: %s", buffer);
        broadcast_message(buffer, client_socket);
    }

    return NULL;
}

void send_welcome_message(int client_socket) {
    const char *welcome_message = "Welcome to the chat server!\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);
}

void broadcast_message(char *message, int sender_socket) {
    // Lock the clients mutex
    pthread_mutex_lock(&clients_mutex);
    
    for (int i = 0; i < client_count; i++) {
        if (clients[i] != sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }

    // Unlock the mutex
    pthread_mutex_unlock(&clients_mutex);
}

void remove_client(int client_socket) {
    // Lock the clients mutex
    pthread_mutex_lock(&clients_mutex);
    
    for (int i = 0; i < client_count; i++) {
        if (clients[i] == client_socket) {
            clients[i] = clients[--client_count]; // Remove client
            printf("Client disconnected, total clients: %d\n", client_count);
            break;
        }
    }

    // Unlock the mutex
    pthread_mutex_unlock(&clients_mutex);
}