//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int client_sockets[MAX_CLIENTS];
int client_count = 0;
pthread_mutex_t clients_mutex;

void *handle_client(void *client_socket);
void broadcast_message(const char *message, int sender_socket);
void remove_client(int client_socket);

int main() {
    int server_socket, new_socket;
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);

    pthread_mutex_init(&clients_mutex, NULL);

    // Creating socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Binding socket to the port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        if ((new_socket = accept(server_socket, (struct sockaddr *)&address, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }
        pthread_t tid;
        pthread_create(&tid, NULL, handle_client, (void *)&new_socket);
    }
    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    int read_size;
    
    // Adding new client to the array
    pthread_mutex_lock(&clients_mutex);
    client_sockets[client_count++] = sock;
    pthread_mutex_unlock(&clients_mutex);
    
    while ((read_size = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[read_size] = '\0';
        printf("Received: %s", buffer);
        broadcast_message(buffer, sock);
    }
    
    if (read_size == 0) {
        printf("Client disconnected\n");
    } else if (read_size < 0) {
        perror("Read failed");
    }

    remove_client(sock);
    return NULL;
}

void broadcast_message(const char *message, int sender_socket) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != sender_socket) {
            write(client_sockets[i], message, strlen(message));
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}

void remove_client(int client_socket) {
    pthread_mutex_lock(&clients_mutex);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == client_socket) {
            client_sockets[i] = client_sockets[--client_count]; // Replace with last client
            break;
        }
    }
    pthread_mutex_unlock(&clients_mutex);
}