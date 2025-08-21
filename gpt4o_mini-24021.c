//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096
#define HEADERS "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define HTML_RESPONSE "<html><head><title>Simple Web Server</title></head><body><h1>Welcome to Your Simple Web Server!</h1><p>Current Time: %s</p></body></html>"

// Function to get the current time as a string
void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Function to handle each client connection
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    
    // Read the request
    int bytes_received = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_received < 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }

    buffer[bytes_received] = '\0'; // Null terminate the buffer

    // Prepare HTML response
    char current_time[64];
    get_current_time(current_time, sizeof(current_time));
    snprintf(response, sizeof(response), HEADERS HTML_RESPONSE, current_time);
    
    // Send response
    write(client_socket, response, strlen(response));

    // Close the client socket
    close(client_socket);
}

// Main function to initialize and run the server
int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    // Main loop to accept and handle client connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        handle_client(client_socket);
    }

    // Clean up
    close(server_socket);
    return 0;
}