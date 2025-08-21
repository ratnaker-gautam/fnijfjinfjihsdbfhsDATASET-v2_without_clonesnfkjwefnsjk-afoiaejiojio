//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Clear the buffer
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the client's request
    read_size = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (read_size < 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }

    // Respond to GET request
    if (strncmp(buffer, "GET", 3) == 0) {
        const char *http_header = 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n"
            "\r\n";
        
        const char *html_content =
            "<html><head><title>Simple Web Server</title></head>"
            "<body><h1>Hello, World!</h1>"
            "<p>This is a simple C web server.</p></body></html>";

        // Send header
        write(client_socket, http_header, strlen(http_header));
        // Send HTML content
        write(client_socket, html_content, strlen(html_content));
    } else {
        const char *http_header =
            "HTTP/1.1 400 Bad Request\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n"
            "\r\n";
        
        const char *html_content =
            "<html><head><title>Bad Request</title></head>"
            "<body><h1>400 Bad Request</h1>"
            "<p>Only GET requests are supported.</p></body></html>";

        // Send header
        write(client_socket, http_header, strlen(http_header));
        // Send HTML content
        write(client_socket, html_content, strlen(html_content));
    }

    // Close the socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket");
        return EXIT_FAILURE;
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Server is running on http://localhost:%d\n", PORT);

    while (1) {
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Close the server socket (unreachable in this example due to the infinite loop)
    close(server_socket);
    return EXIT_SUCCESS;
}