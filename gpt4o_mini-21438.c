//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read the client's request
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Error reading from socket");
        close(client_socket);
        return;
    }
    
    // Null terminate the buffer to treat it as a string
    buffer[bytes_read] = '\0';
    printf("Received request:\n%s\n", buffer);

    // Create a simple HTTP response
    char response[BUFFER_SIZE];
    const char *http_header = "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: ";
    const char *content = "<html><body><h1>Hello, World!</h1><p>This is a simple web server.</p></body></html>";
    int content_length = strlen(content);

    // Create response
    snprintf(response, sizeof(response), "%s%d\n\n%s", http_header, content_length, content);

    // Send the HTTP response
    write(client_socket, response, strlen(response));
    
    // Close the client socket
    close(client_socket);
    printf("Response sent and connection closed.\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_len = sizeof(client_address);

    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Cannot create socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    server_address.sin_family = AF_INET; 
    server_address.sin_addr.s_addr = INADDR_ANY; 
    server_address.sin_port = htons(PORT); 

    // Bind the socket to the specified port and address
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Main server loop
    while (1) {
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_len);
        if (client_socket < 0) {
            perror("Error on accept");
            continue;
        }

        // Handle client in a simple way, just call the function directly
        handle_client(client_socket);
    }

    // Close the server socket (not reached in this loop)
    close(server_socket);
    return 0;
}