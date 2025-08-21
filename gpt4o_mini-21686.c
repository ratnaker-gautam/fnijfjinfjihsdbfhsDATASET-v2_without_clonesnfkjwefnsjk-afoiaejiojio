//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HTML_RESPONSE "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<!DOCTYPE html><html><head><title>Hello World</title></head><body><h1>Welcome to My Simple Web Server!</h1></body></html>"

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read the incoming request
    bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }
    buffer[bytes_read] = '\0'; // Null terminate the buffer

    printf("Received request:\n%s\n", buffer);

    // Handle the GET request
    if (strstr(buffer, "GET")) {
        // Send HTTP response
        write(client_socket, HTML_RESPONSE, strlen(HTML_RESPONSE));
    } else {
        // Handle unsupported methods
        const char *error_response = "HTTP/1.1 405 Method Not Allowed\r\n\r\n";
        write(client_socket, error_response, strlen(error_response));
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP
    server_addr.sin_port = htons(PORT); // Port number

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind socket");
        close(server_socket);
        return 1;
    }

    // Start listening
    if (listen(server_socket, 10) < 0) {
        perror("Failed to listen on socket");
        close(server_socket);
        return 1;
    }

    printf("Server running on http://localhost:%d\n", PORT);

    // Handle clients in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue; // Proceed to the next iteration
        }

        // Handle the client connection in a separate function
        handle_client(client_socket);
    }

    // Close the server socket (never reached in this code)
    close(server_socket);
    return 0;
}