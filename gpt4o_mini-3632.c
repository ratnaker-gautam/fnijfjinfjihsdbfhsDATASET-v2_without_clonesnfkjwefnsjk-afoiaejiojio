//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    char response[BUFFER_SIZE] = {0};
    time_t now;
    struct tm *tm_info;

    while (1) {
        // Clear buffer
        memset(buffer, 0, BUFFER_SIZE);
        
        // Read message from client
        int n = read(new_socket, buffer, BUFFER_SIZE);
        if (n <= 0) {
            perror("Client disconnected or error in read");
            break; 
        }

        // Get current time
        time(&now);
        tm_info = localtime(&now);
        strftime(response, BUFFER_SIZE, "Server received: %s\nCurrent server time: %Y-%m-%d %H:%M:%S", tm_info);
        
        // Send response back to client
        snprintf(response + strlen(response), BUFFER_SIZE - strlen(response), "\nYour message: %s", buffer);
        send(new_socket, response, strlen(response), 0);
    }

    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;    // IPv4
    address.sin_addr.s_addr = INADDR_ANY;  // Binding to all interfaces
    address.sin_port = htons(PORT);   // Port number

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        printf("New connection accepted...\n");

        // Handle the client in a separate function
        handle_client(new_socket);
    }

    close(server_fd);
    return 0;
}