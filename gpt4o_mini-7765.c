//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond_to_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer)-1);
    buffer[bytes_read] = '\0';
    
    if (bytes_read > 0) {
        // Simple HTML content
        const char *http_response_template = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n\r\n"
        "<!DOCTYPE html>"
        "<html>"
        "<head><title>Hello, C Browser Plugin!</title></head>"
        "<body><h1>Welcome to the C Browser Plugin!</h1>"
        "<p>This is a simple web server running a C program.</p>"
        "<form method='GET' action='/submit'>"
        "<input type='text' name='username' placeholder='Enter your name'>"
        "<input type='submit' value='Submit'>"
        "</form></body></html>";

        // Send response
        write(client_socket, http_response_template, strlen(http_response_template));
    }
}

void start_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_len = sizeof(client_address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for clients
    if (listen(server_socket, 5) < 0) {
        perror("Error listening");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Server is running on http://localhost:%d\n", PORT);
    
    while (1) {
        // Accept client connections
        client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_len);
        if (client_socket < 0) {
            perror("Error accepting connection");
            continue;
        }
        respond_to_client(client_socket);
        close(client_socket);
    }
}

int main() {
    start_server();
    return 0;
}