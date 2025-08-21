//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void broadcast_message(char *message, int sender_socket);

int client_sockets[MAX_CLIENTS];
int num_clients = 0;

int main() {
    int server_socket, new_client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((new_client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Add the new client's socket to the list
        if (num_clients < MAX_CLIENTS) {
            client_sockets[num_clients++] = new_client_socket;
            printf("New client connected: %d\n", new_client_socket);
            send(new_client_socket, "Welcome to the chat server!\n", 30, 0);
        } else {
            printf("Max clients reached, rejecting: %d\n", new_client_socket);
            close(new_client_socket);
        }

        // Handle the new client in a separate thread or process
        if (fork() == 0) {
            close(server_socket); // Child does not need the server socket
            handle_client(new_client_socket);
            exit(0); // Exit child process
        }
        close(new_client_socket); // Parent closes connected socket
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            printf("Client disconnected: %d\n", client_socket);
            break;
        }

        // Broadcast received message to all clients
        printf("Message from %d: %s", client_socket, buffer);
        broadcast_message(buffer, client_socket);
    }

    // Remove client from list
    for (int i = 0; i < num_clients; i++) {
        if (client_sockets[i] == client_socket) {
            client_sockets[i] = client_sockets[--num_clients];
            break;
        }
    }

    close(client_socket);
}

void broadcast_message(char *message, int sender_socket) {
    for (int i = 0; i < num_clients; i++) {
        if (client_sockets[i] != sender_socket) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}