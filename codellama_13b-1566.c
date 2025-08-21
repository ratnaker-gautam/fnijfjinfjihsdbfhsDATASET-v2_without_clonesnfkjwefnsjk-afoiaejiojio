//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define MAX_BUFFER_SIZE 1024

// Client
int client_socket;
struct sockaddr_in client_addr;

// Server
int server_socket;
struct sockaddr_in server_addr;

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, MAX_BUFFER_SIZE);
    recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);
    printf("Received message from client: %s\n", buffer);
    send(client_socket, "Hello, client!", strlen("Hello, client!"), 0);
    close(client_socket);
}

int main() {
    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Failed to create server socket");
        exit(1);
    }

    // Setup server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server address to socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Failed to bind server address to socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        perror("Failed to listen for incoming connections");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &(socklen_t){sizeof(client_addr)});
        if (client_socket == -1) {
            perror("Failed to accept incoming connection");
            continue;
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle client connection
        handle_client(client_socket);
    }

    close(server_socket);

    return 0;
}