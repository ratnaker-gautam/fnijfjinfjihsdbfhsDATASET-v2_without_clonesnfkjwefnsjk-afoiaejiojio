//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024
#define DEFAULT_PORT 8080
#define MAX_CLIENTS 10

// Function prototypes
void start_server(int port, int max_clients);
void handle_client(int client_socket);
void configure_server(int *port, int *max_clients);

int main() {
    int port = DEFAULT_PORT;
    int max_clients = MAX_CLIENTS;

    // Configure server options
    configure_server(&port, &max_clients);

    // Start the echo server
    start_server(port, max_clients);

    return 0;
}

// Configure server settings based on user input
void configure_server(int *port, int *max_clients) {
    printf("Configurable Echo Server\n");

    printf("Enter port (default %d): ", DEFAULT_PORT);
    char port_input[10];
    fgets(port_input, sizeof(port_input), stdin);
    if (strlen(port_input) > 1) {
        *port = atoi(port_input);
    }

    printf("Enter maximum clients (default %d): ", MAX_CLIENTS);
    char clients_input[10];
    fgets(clients_input, sizeof(clients_input), stdin);
    if (strlen(clients_input) > 1) {
        *max_clients = atoi(clients_input);
    }
}

// Start the echo server
void start_server(int port, int max_clients) {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Bind the socket to the desired port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, max_clients) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d with max clients %d\n", port, max_clients);

    while (true) {
        // Accept a new client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            continue;
        }

        // Handle the new client in a separate function
        handle_client(new_socket);
    }
}

// Handle communication with a connected client
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int bytes_read;

    // Communicate with the client
    while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
        // Echo the received message back to the client
        write(client_socket, buffer, bytes_read);
        memset(buffer, 0, sizeof(buffer)); // Clear the buffer
    }

    if (bytes_read == 0) {
        printf("Client disconnected.\n");
    } 
    else {
        perror("read");
    }

    // Close the client socket
    close(client_socket);
}