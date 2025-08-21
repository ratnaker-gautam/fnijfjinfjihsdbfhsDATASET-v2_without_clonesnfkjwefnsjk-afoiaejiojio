//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256
#define NAME_SIZE 30

// Store client details
typedef struct {
    int socket;
    char name[NAME_SIZE];
} Client;

// Array of clients
Client clients[MAX_CLIENTS];
int client_count = 0;

// Function to broadcast messages to all connected clients
void broadcast_message(const char *message, int sender_socket) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i].socket != sender_socket) {
            send(clients[i].socket, message, strlen(message), 0);
        }
    }
}

// Function to handle individual client
void *client_handler(void *arg) {
    int socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    char welcome_message[BUFFER_SIZE];
    snprintf(welcome_message, sizeof(welcome_message), "Welcome to the cheerful chat server!\n");

    // Send welcome message to the newly connected client
    send(socket, welcome_message, strlen(welcome_message), 0); 

    // Get the name of the client
    recv(socket, clients[client_count].name, NAME_SIZE, 0);
    clients[client_count].socket = socket;
    client_count++;

    char message[BUFFER_SIZE];
    while (1) {
        // Clear the buffer
        memset(buffer, 0, sizeof(buffer));

        // Receive message from client
        int bytes_received = recv(socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            break; // Connection was closed
        }

        // Prepare the message to broadcast
        snprintf(message, sizeof(message), "%s: %s\n", clients[client_count - 1].name, buffer);
        printf("%s", message); // Print to server console
        broadcast_message(message, socket);
    }

    // Remove client from the list
    close(socket);
    client_count--;
    printf("%s has left the chat.\n", clients[client_count].name);
    return NULL;
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    listen(server_socket, MAX_CLIENTS);
    printf("Chat server is up and running! 🎉\n");

    // Main loop to accept clients
    while (1) {
        // Accept a new client
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (new_socket < 0) {
            perror("Error accepting new client");
            continue;
        }

        // Create a new thread for the client
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, client_handler, (void *)&new_socket);
        pthread_detach(thread_id); // Automatically clean up after thread terminates
    }

    // Close server socket
    close(server_socket);
    return 0;
}