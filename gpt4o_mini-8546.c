//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

// Function prototypes
void handle_connection(int client_socket);
void log_message(const char *message);

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Configure address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    log_message("Firewall server started. Listening for incoming connections...");

    // Main loop to accept incoming connection requests
    while (1) {
        // Accept a connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        log_message("New connection accepted.");
        handle_connection(client_socket);
    }

    return 0;
}

// Function to handle the incoming connection
void handle_connection(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int read_size;

    // Read data from the client
    if ((read_size = read(client_socket, buffer, BUFFER_SIZE)) > 0) {
        log_message("Received data from client...");
        buffer[read_size] = '\0'; // Null-terminate the received data
        log_message(buffer); // Log the received message

        // Simple firewall rule: block malicious patterns
        if (strstr(buffer, "DROP") || strstr(buffer, "DELETE")) {
            log_message("Malicious action detected! Connection will be closed.");
            write(client_socket, "Connection Blocked: Malicious attempt detected.", 47);
        } else {
            log_message("Data is safe. Processing...");
            write(client_socket, "Data received safely.", 20);
        }
    } else if (read_size == 0) {
        log_message("Client disconnected.");
    } else {
        perror("Read failed");
    }

    // Close the client socket
    close(client_socket);
    log_message("Client socket closed.");
}

// Function to log messages to the console
void log_message(const char *message) {
    printf("[%s] %s\n", __TIME__, message);
}