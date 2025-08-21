//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 256

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    time_t current_time;
    struct tm *time_info;
    
    // Clean the buffer
    memset(buffer, 0, BUFFER_SIZE);

    // Receive request from client
    read(client_socket, buffer, BUFFER_SIZE);
    printf("Received request: %s\n", buffer);
    
    // Get current time
    time(&current_time);
    time_info = localtime(&current_time);
    
    // Format time into a string
    char time_string[BUFFER_SIZE];
    strftime(time_string, BUFFER_SIZE, "Current Time: %Y-%m-%d %H:%M:%S", time_info);
    
    // Send current time to client
    send(client_socket, time_string, strlen(time_string), 0);
    printf("Sent time to client: %s\n", time_string);
    
    // Close the client socket
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addr_len = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Start listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is listening on port %d...\n", PORT);
    
    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addr_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        
        // Handle the client request in a separate function
        handle_client(client_socket);
    }

    return 0;
}