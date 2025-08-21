//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: inquisitive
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
pthread_mutex_t lock;

void *handle_client(void *arg);
void broadcast_message(const char *message, int sender_sock);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    pthread_mutex_init(&lock, NULL);

    // Creating socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Binding
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listening
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        // Accepting a new client
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Manage clients
        pthread_mutex_lock(&lock);
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = client_socket;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, handle_client, (void *)&client_socket);
        } else {
            printf("Max clients reached. Connection rejected.\n");
            close(client_socket);
        }
        pthread_mutex_unlock(&lock);
    }

    // Cleanup
    close(server_socket);
    pthread_mutex_destroy(&lock);
    return 0;
}

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int n;

    while ((n = read(client_socket, buffer, sizeof(buffer)-1)) > 0) {
        buffer[n] = '\0'; // Null-terminate the buffer
        printf("Client: %s", buffer);
        
        // Broadcast message to other clients
        broadcast_message(buffer, client_socket);
    }

    // Client disconnected
    printf("Client disconnected: %d\n", client_socket);
    pthread_mutex_lock(&lock);
    
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == client_socket) {
            // Close client socket and shift array
            close(client_sockets[i]);
            for (int j = i; j < client_count - 1; j++) {
                client_sockets[j] = client_sockets[j + 1];
            }
            client_count--;
            break;
        }
    }

    pthread_mutex_unlock(&lock);
    return NULL;
}

void broadcast_message(const char *message, int sender_sock) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < client_count; i++) {
        // Do not send the message to the sender
        if (client_sockets[i] != sender_sock) {
            write(client_sockets[i], message, strlen(message));
        }
    }
    pthread_mutex_unlock(&lock);
}