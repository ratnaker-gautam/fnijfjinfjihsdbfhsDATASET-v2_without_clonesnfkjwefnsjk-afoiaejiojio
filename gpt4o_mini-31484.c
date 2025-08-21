//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char *response;
    int bytes_read;

    // Read the request from the client
    bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }
    buffer[bytes_read] = '\0'; // Null-terminate the string

    // Check if the request is a GET
    if (strstr(buffer, "GET") == buffer) {
        // Create a simple HTML response
        response = "HTTP/1.1 200 OK\r\n"
                   "Content-Type: text/html\r\n"
                   "Connection: close\r\n\r\n"
                   "<html>"
                   "<head><title>Welcome to My Simple Web Server</title></head>"
                   "<body><h1>Hello, World!</h1>"
                   "<p>This is a simple web server written in C!</p>"
                   "</body>"
                   "</html>";

        // Send the response back to the client
        write(client_socket, response, strlen(response));
    } else {
        // If not a GET request, send a 404 response
        response = "HTTP/1.1 404 Not Found\r\n"
                   "Content-Type: text/html\r\n"
                   "Connection: close\r\n\r\n"
                   "<html>"
                   "<head><title>404 Not Found</title></head>"
                   "<body><h1>404 Not Found</h1>"
                   "<p>The page you are looking for does not exist.</p>"
                   "</body>"
                   "</html>";

        write(client_socket, response, strlen(response));
    }

    // Close the socket for the current client
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_len = sizeof(client_address);

    // Create a socket for the server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY; // Accept connections from any address
    server_address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Could not bind socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Could not listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Simple Web Server is running on port %d...\n", PORT);

    // Accept incoming connections in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }

        printf("Accepted a new connection!\n");
        
        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Close the server socket (unreachable in this loop)
    close(server_socket);
    return 0;
}