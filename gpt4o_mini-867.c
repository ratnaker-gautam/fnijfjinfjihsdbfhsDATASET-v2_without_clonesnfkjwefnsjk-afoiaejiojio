//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void *handle_client(void *arg);
void broadcast_message(const char *message, int sender_fd);
void remove_client(int client_fd);

int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t client_lock;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    pthread_mutex_init(&client_lock, NULL);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Set options for socket file descriptor
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options error");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Define the server address and port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the network
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        // Accept new client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept error");
            continue;
        }

        pthread_mutex_lock(&client_lock);
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = new_socket;
            printf("New client connected: socket %d\n", new_socket);
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *)&new_socket);
            pthread_detach(thread_id);
        } else {
            printf("Max client limit reached. Connection refused for socket %d\n", new_socket);
            close(new_socket);
        }
        pthread_mutex_unlock(&client_lock);
    }

    // Clean up resources (not reached in current infinite loop)
    close(server_fd);
    pthread_mutex_destroy(&client_lock);
    return 0;
}

void *handle_client(void *arg) {
    int socket_fd = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(socket_fd, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0';
        printf("Message from socket %d: %s", socket_fd, buffer);
        broadcast_message(buffer, socket_fd);
    }

    // Handle socket closure
    if (bytes_read == 0) {
        printf("Client disconnected: socket %d\n", socket_fd);
    } else {
        perror("Read error");
    }

    remove_client(socket_fd);
    close(socket_fd);
    return NULL;
}

void broadcast_message(const char *message, int sender_fd) {
    pthread_mutex_lock(&client_lock);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != sender_fd) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&client_lock);
}

void remove_client(int client_fd) {
    pthread_mutex_lock(&client_lock);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == client_fd) {
            client_sockets[i] = client_sockets[--client_count]; // Replace with last socket
            break;
        }
    }
    pthread_mutex_unlock(&client_lock);
    printf("Removed client: socket %d\n", client_fd);
}