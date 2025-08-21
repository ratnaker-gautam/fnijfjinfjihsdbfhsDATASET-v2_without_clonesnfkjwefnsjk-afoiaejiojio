//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void serve_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    
    // Read the HTTP request
    read(client_socket, buffer, sizeof(buffer) - 1);
    printf("Received request:\n%s\n", buffer);
    
    // Prepare response
    const char *response =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Simple Web Server</title></head>"
        "<body><h1>Welcome to my simple web server!</h1>"
        "<p>This is a simple web server written in C.</p>"
        "<p>Enjoy!</p>"
        "</body>"
        "</html>";
    
    // Send the HTTP response
    write(client_socket, response, strlen(response));
    
    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    
    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        return 1;
    }
    
    // Configure server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT); // Convert port number to network byte order
    
    // Bind the socket to the specified IP and PORT
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return 1;
    }
    
    // Start listening for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        return 1;
    }
    
    printf("Server is running on http://localhost:%d\n", PORT);
    
    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        
        // Serve the client
        serve_client(client_socket);
    }
    
    // Close the server socket (this line will never be reached)
    close(server_socket);
    return 0;
}