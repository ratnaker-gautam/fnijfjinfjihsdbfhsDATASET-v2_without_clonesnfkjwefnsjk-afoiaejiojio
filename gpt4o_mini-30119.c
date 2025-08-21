//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

// Function to log events
void log_event(const char *event) {
    FILE *logfile = fopen("server.log", "a");
    if (logfile == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(logfile, "%s\n", event);
    fclose(logfile);
}

// Function to handle incoming connections
void handle_connection(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received;

    // Reset the buffer
    memset(buffer, 0, sizeof(buffer));
    
    // Attempt to receive data, paranoid about errors
    if ((bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) < 0) {
        perror("recv failed");
        log_event("Error: Failed to receive data from client");
        close(client_socket);
        return;
    }

    // Log the received message
    log_event("Received data from client");

    // Prepare a response
    const char *response = "Hello, Client! Your message was received.";
    send(client_socket, response, strlen(response), 0);
    log_event("Sent response to client");

    // Close the client connection
    close(client_socket);
    log_event("Closed client connection");
}

// Main server function
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket and paranoid error checking
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        log_event("Critical error: Unable to create socket");
        exit(EXIT_FAILURE);
    }
    log_event("Socket created successfully");

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket and paranoia again
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        log_event("Critical error: Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    log_event("Socket bound to port");

    // Begin listening for connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("listen failed");
        log_event("Critical error: Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    log_event("Listening for connections...");

    // Main loop to accept connections
    while (1) {
        // Accept a connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("accept failed");
            log_event("Error: Accept failed");
            continue;  // Continue to listen for next connection
        }
        log_event("Accepted a new client connection");

        // Handle the new connection
        handle_connection(client_socket);
    }

    // Cleanup (unreachable code)
    close(server_socket);
    log_event("Server shutting down");
    return 0;
}