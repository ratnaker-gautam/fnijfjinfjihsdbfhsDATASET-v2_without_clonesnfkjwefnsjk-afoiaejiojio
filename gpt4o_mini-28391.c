//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t clients_mutex = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *arg);
void broadcast_message(const char *message, int sender_id);
void remove_client(int client_id);

int main() {
    int server_fd, new_client;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting up address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d.\n", PORT);

    while (1) {
        // Accept new client connection
        if ((new_client = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Add client to the clients array
        pthread_mutex_lock(&clients_mutex);
        if (client_count < MAX_CLIENTS) {
            clients[client_count++] = new_client;
            printf("New client connected: %d\n", new_client);
        } else {
            printf("Max clients connected. Rejecting client %d.\n", new_client);
            close(new_client);
            pthread_mutex_unlock(&clients_mutex);
            continue;
        }
        pthread_mutex_unlock(&clients_mutex);

        // Create a new thread for the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void*)&new_client) != 0) {
            perror("Failed to create thread");
        }
    }

    return 0;
}

void *handle_client(void *arg) {
    int client_sock = *(int*)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_sock, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0';
        printf("Client %d: %s\n", client_sock, buffer);

        // Broadcast the message to other clients
        broadcast_message(buffer, client_sock);
    }

    // Handle client disconnection
    if (bytes_read == 0) {
        printf("Client %d disconnected.\n", client_sock);
    } else {
        perror("Read error");
    }
    
    remove_client(client_sock);
    close(client_sock);
    return NULL;
}

void broadcast_message(const char *message, int sender_id) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < client_count; i++) {
        if (clients[i] != sender_id) {
            send(clients[i], message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

void remove_client(int client_id) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < client_count; i++) {
        if (clients[i] == client_id) {
            clients[i] = clients[client_count - 1]; // Replace with last client
            client_count--;
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}