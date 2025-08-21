//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket);
void respond_with_error(int client_socket);
void respond_with_current_time(int client_socket);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 1) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    // Main loop to accept and handle clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Client acceptance failed");
            continue; // Skip to the next iteration on error
        }
        
        // Handle the client in a separate function
        handle_client(client_socket);
        close(client_socket);
    }

    // Close the server socket (unreachable code)
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t read_size;

    // Read the client's request
    read_size = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (read_size < 0) {
        perror("Read failed");
        return;
    }
    buffer[read_size] = '\0';
    
    // Check the requested resource
    if (strstr(buffer, "GET /time") != NULL) {
        respond_with_current_time(client_socket);
    } else {
        respond_with_error(client_socket);
    }
}

void respond_with_current_time(int client_socket) {
    char response[BUFFER_SIZE];
    time_t current_time = time(NULL);
    char* time_string = ctime(&current_time);

    // Format the HTTP response
    snprintf(response, sizeof(response),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n\r\n"
        "Current Time: %s",
        strlen(time_string), time_string);

    // Send the response
    write(client_socket, response, strlen(response));
}

void respond_with_error(int client_socket) {
    const char* response = 
        "HTTP/1.1 404 Not Found\r\n"
        "Content-Type: text/plain\r\n"
        "Content-Length: 24\r\n"
        "Connection: close\r\n\r\n"
        "404 Not Found\n";

    // Send the error response
    write(client_socket, response, strlen(response));
}