//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int clients[MAX_CLIENTS] = {0}; // Array to hold client sockets
int client_count = 0; // Number of current clients

void broadcast_message(char *message, int sender_fd) {
    for (int i = 0; i < client_count; i++) {
        // Send the message to all connected clients except the sender
        if (clients[i] != sender_fd) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received message
        printf("Client: %s", buffer); // Print the message to the server console
        broadcast_message(buffer, client_socket); // Broadcast the message to others
    }

    // Handle disconnection
    for (int i = 0; i < client_count; i++) {
        if (clients[i] == client_socket) {
            close(client_socket);
            clients[i] = 0; // Mark the slot as available
            printf("Client disconnected.\n");
            break;
        }
    }
}

void add_client(int client_socket) {
    if (client_count < MAX_CLIENTS) {
        clients[client_count++] = client_socket; // Add new client to the array
        printf("New client connected. Total clients: %d\n", client_count);
    } else {
        printf("Max clients reached. Closing connection...\n");
        close(client_socket);
    }
}

void sigchld_handler(int s) {
    // Prevent zombie processes
    while(waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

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
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    signal(SIGCHLD, sigchld_handler); // Reap dead processes
    printf("Listening for clients on port %d...\n", PORT);

    while (1) {
        // Accept a new client
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // On failure, continue to accept other clients
        }

        add_client(client_socket); // Add the new client
        if (fork() == 0) {
            close(server_socket); // Child process doesn't need the listener
            handle_client(client_socket); // Handle communication with the client
            exit(0);
        }
        close(client_socket); // Parent process closes its copy of the socket
    }

    close(server_socket); // Close server socket
    return 0;
}