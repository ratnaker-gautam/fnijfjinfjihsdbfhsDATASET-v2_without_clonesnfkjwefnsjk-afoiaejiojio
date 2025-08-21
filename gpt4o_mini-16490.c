//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HEADER_SIZE 2048

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char response[HEADER_SIZE];
    
    // Read request from client
    memset(buffer, 0, BUFFER_SIZE);
    read(client_socket, buffer, BUFFER_SIZE - 1);
    
    // Print the received request to the console for debugging purposes
    printf("Received request:\n%s\n", buffer);

    // Prepare a simple HTML response
    const char *html_response = "<html><body><h1>Hello, World!</h1><p>This is a simple C web server!</p></body></html>";
    snprintf(response, HEADER_SIZE, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %zu\r\n\r\n%s", strlen(html_response), html_response);
    
    // Send the response back to the client
    write(client_socket, response, strlen(response));
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT); // Set the port

    // Bind the socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    listen(server_socket, 5);
    printf("Server is listening on port %d\n", PORT);

    // Main server loop to accept and handle client connections
    while (1) {
        // Accept a new connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Error accepting connection");
            continue; // Go back to listening for connections
        }

        // Handle the client request in a separate function
        handle_client(client_socket);
    }

    // Close the server socket before exiting (not normally reached)
    close(server_socket);
    return 0;
}