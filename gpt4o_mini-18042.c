//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to create a socket and handle errors gracefully
int create_socket() {
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock_fd;
}

// Function to set up the server
void setup_server(int server_fd, struct sockaddr_in *address) {
    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)address, sizeof(*address)) < 0) {
        perror("Binding failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
}

// Function to handle the client connection
void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    const char *greeting = "Hello from Server!";
    
    // Sending a greeting message
    send(new_socket, greeting, strlen(greeting), 0);
    printf("Greeting message sent\n");
    
    // Receiving a message from the client
    int valread = read(new_socket, buffer, BUFFER_SIZE);
    printf("Received message: %s\n", buffer);

    // Close the client socket after communication
    close(new_socket);
}

// The main server function
int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Gratefully acknowledging that sockets are creations of networking magic
    printf("Starting Server...\n");
    
    // Creating socket
    server_fd = create_socket();
    
    // Setting socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    // Configuring server address
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accepting connections from any address
    address.sin_port = htons(PORT); // Specifying the port number
    
    // Setting up the server
    setup_server(server_fd, &address);
    
    printf("Server setup complete. Waiting for connections...\n");
    
    // Accepting incoming connections in a loop
    while (1) {
        // Accepting a new connection
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (new_socket < 0) {
            perror("Accepting connection failed");
            close(server_fd);
            exit(EXIT_FAILURE);
        }
        
        // Gratefully handling the client
        printf("Client connected...\n");
        handle_client(new_socket);
        printf("Client disconnected, awaiting next connection...\n");
    }
    
    // Server should typically be shut down gracefully
    close(server_fd);
    return 0;
}