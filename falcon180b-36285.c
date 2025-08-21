//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

// Function to handle client requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    // Receive data from client
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        printf("Client disconnected\n");
        close(client_socket);
        return;
    }

    // Echo received data back to client
    send(client_socket, buffer, strlen(buffer), 0);

    // Close client socket
    close(client_socket);
}

int main() {
    int server_socket;
    struct sockaddr_in server_addr;
    int opt = 1;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Failed to create socket\n");
        return 1;
    }

    // Set socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Failed to set socket options\n");
        return 2;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to bind socket\n");
        return 3;
    }

    // Listen for client connections
    if (listen(server_socket, BACKLOG) < 0) {
        printf("Failed to listen on socket\n");
        return 4;
    }

    printf("Server started on port %d\n", PORT);

    // Accept client connections
    int client_socket;
    while (1) {
        socklen_t client_addr_size;
        if ((client_socket = accept(server_socket, (struct sockaddr *)&server_addr, &client_addr_size)) < 0) {
            printf("Failed to accept client connection\n");
            continue;
        }

        // Handle client request in a new thread
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *)handle_client, (void *)&client_socket);
    }

    close(server_socket);
    return 0;
}