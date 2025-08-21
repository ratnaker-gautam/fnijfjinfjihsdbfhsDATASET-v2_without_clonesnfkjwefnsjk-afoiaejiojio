//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer) - 1);
    
    // Log incoming request
    printf("Received request:\n%s\n", buffer);
    
    // Basic HTML content
    const char *response_header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
    const char *html_content = "<html><head><title>Simple Web Server</title></head>"
                               "<body><h1>Welcome to the Simple Web Server!</h1>"
                               "<p>This is a demo of a simple web server written in C.</p>"
                               "<p>Enjoy your stay!</p></body></html>";
    
    // Send response to the client
    send(client_socket, response_header, strlen(response_header), 0);
    send(client_socket, html_content, strlen(html_content), 0);
    
    // Close the socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_length = sizeof(client_addr);
    
    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Server is running on port %d...\n", PORT);
    
    // Accept loop, handle clients in a loop
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_length);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        
        // Handle client request in a separate function
        handle_client(client_socket);
    }
    
    // Close the server socket (unreachable in this example)
    close(server_socket);
    return 0;
}