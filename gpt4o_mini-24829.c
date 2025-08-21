//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void *handle_client(void *client_socket);
void accept_connections(int server_socket);

int main() {
    int server_socket, opt = 1;
    struct sockaddr_in address;
    
    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Define server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);
    accept_connections(server_socket);
    
    return 0;
}

// Function to accept and handle connections
void accept_connections(int server_socket) {
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    int client_socket;

    // Accept new connections recursively
    while ((client_socket = accept(server_socket, (struct sockaddr *)&address, &addrlen)) >= 0) {
        printf("New client connected\n");
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_socket);
        pthread_detach(thread_id); // Automatically release the thread once it finishes
    }

    // If accept fails
    if (client_socket < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }
}

// Function to handle each client
void *handle_client(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, BUFFER_SIZE)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("Client says: %s", buffer);
        // Echo the message back to the client
        send(sock, buffer, bytes_read, 0);
    }

    if (bytes_read == 0) {
        printf("Client disconnected\n");
    } else {
        perror("Read error");
    }
    
    close(sock);
    return NULL;
}