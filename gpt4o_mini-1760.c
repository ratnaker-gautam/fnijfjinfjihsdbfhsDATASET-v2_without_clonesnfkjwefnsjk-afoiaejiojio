//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define QUEUE_SIZE 5

void handle_client(int client_socket);
void *thread_function(void *arg);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Fill server information
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Start listening for clients
    if (listen(server_socket, QUEUE_SIZE) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Server listening on port %d\n", PORT);
    
    while (1) {
        // Accept client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Client accept failed");
            continue;
        }
        
        printf("Client connected\n");
        
        // Handle client request
        handle_client(client_socket);
        
        // Close the client socket
        close(client_socket);
        printf("Client disconnected\n");
    }
    
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;
    
    // Read message from client
    bytes_received = read(client_socket, buffer, BUFFER_SIZE);
    if (bytes_received < 0) {
        perror("Error reading from socket");
        return;
    }
    
    buffer[bytes_received] = '\0'; // Null-terminate the received string
    printf("Received from client: %s\n", buffer);
    
    // Prepare response
    char response[BUFFER_SIZE];
    snprintf(response, BUFFER_SIZE, "Echo: %s", buffer);
    
    // Send response back to client
    if (write(client_socket, response, strlen(response)) < 0) {
        perror("Error writing to socket");
        return;
    }
    
    printf("Response sent to client: %s\n", response);
}