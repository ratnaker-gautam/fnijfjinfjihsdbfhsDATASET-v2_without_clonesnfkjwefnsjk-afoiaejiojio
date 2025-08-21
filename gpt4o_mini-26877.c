//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void *client_handler(void *client_socket);
void broadcast_message(char *message, int sender_socket);

int client_sockets[MAX_CLIENTS];
int active_clients = 0;

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Set server address settings
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return -1;
    }

    // Start listening
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        return -1;
    }

    printf("✨ Chat Server is running on port %d! 🎉\n", PORT);

    while (1) {
        // Accept new clients
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Check for too many clients
        if (active_clients >= MAX_CLIENTS) {
            printf("🚫 Too many clients connected! Connection rejected.\n");
            close(client_socket);
            continue;
        }

        // Add client socket to the array
        client_sockets[active_clients++] = client_socket;

        // Create a new thread for each client
        pthread_t tid;
        if (pthread_create(&tid, NULL, client_handler, (void*)&client_socket) != 0) {
            perror("Failed to create thread");
        }
    }

    close(server_socket);
    return 0;
}

// Function to handle each client
void *client_handler(void *client_socket) {
    int sock = *(int*)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("🎉 New client connected!\n");

    while (1) {
        // Clear buffer
        memset(buffer, 0, BUFFER_SIZE);

        // Receive message from client
        if ((bytes_read = read(sock, buffer, sizeof(buffer) - 1)) <= 0) {
            printf("🚪 Client disconnected.\n");
            close(sock);
            // Remove this socket from the array and decrement active_clients
            for (int i = 0; i < active_clients; i++) {
                if (client_sockets[i] == sock) {
                    client_sockets[i] = client_sockets[--active_clients]; // replace with last client
                    break;
                }
            }
            return NULL;
        }

        // Print message and broadcast to other clients
        buffer[bytes_read] = '\0';
        printf("📩 Received: %s", buffer);
        broadcast_message(buffer, sock);
    }

    return NULL;
}

// Function to broadcast messages to all connected clients
void broadcast_message(char *message, int sender_socket) {
    for (int i = 0; i < active_clients; i++) {
        if (client_sockets[i] != sender_socket) {
            write(client_sockets[i], message, strlen(message));
        }
    }
}