//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Infinite loop to keep the connection alive
    while (1) {
        bzero(buffer, BUFFER_SIZE);
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Client disconnected...\n");
            break; // Exit the loop if error or client disconnects
        }
        printf("Client says: %s\n", buffer);

        // Echo back the received message
        send(client_socket, buffer, bytes_received, 0);
        printf("Echoed: %s\n", buffer);
    }
    
    close(client_socket); // Close client socket
    printf("Connection closed.\n");
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create a TCP socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully!\n");

    // Define server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT);

    // Bind socket to the specified IP and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Socket bound to port %d!\n", PORT);

    // Start listening for connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Listening for connections...\n");

    // Main server loop
    while (1) {
        // Accept a new client connection
        client_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Move to the next iteration to accept more clients
        }
        printf("New client connected!\n");

        // Handle the client in a separate thread using fork
        if (fork() == 0) {
            close(server_fd); // Close server socket in child process
            handle_client(client_socket);
            exit(0); // Exit child process after handling
        }
        close(client_socket); // Close client socket in parent process
    }
    
    return 0; // Program will never reach here in this structure
}