//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: curious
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

// Global array to keep track of client sockets
int client_sockets[MAX_CLIENTS];
int client_count = 0;

// The magical function that starts the adventure
int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Creating the socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed!");
        exit(EXIT_FAILURE);
    }

    // Enabling socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed!");
        exit(EXIT_FAILURE);
    }

    // Magical address settings
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed!");
        exit(EXIT_FAILURE);
    }

    // The server starts listening
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listening failed!");
        exit(EXIT_FAILURE);
    }

    printf("✨ Welcome to the Chat Server! Listening on port %d...\n", PORT);

    // Accept magical connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accepting connection failed!");
            exit(EXIT_FAILURE);
        }

        // Add new socket to the list of clients
        client_sockets[client_count++] = new_socket;

        // Creating a new thread to handle client
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *)&new_socket) != 0) {
            perror("Thread creation failed!");
            exit(EXIT_FAILURE);
        }
    }

    return 0; // This is where the adventure should end; but it never will!
}

// The enchanting function to read and broadcast messages of a client
void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        printf("💬 Message from a client: %s", buffer);
        broadcast_message(buffer, sock);
    }

    // A client has left the chat, let's remove them from our party
    printf("👋 A client has left the chat.\n");
    close(sock);
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == sock) {
            client_sockets[i] = client_sockets[--client_count];
            break;
        }
    }

    pthread_exit(NULL); // Floating away like a feather
}

// The grand function that sends messages to all clients
void broadcast_message(const char *message, int sender_socket) {
    for (int i = 0; i < client_count; i++) {
        // Don't send the message to the sender
        if (client_sockets[i] != sender_socket) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}