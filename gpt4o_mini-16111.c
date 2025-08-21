//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: curious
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

    // Read the client's request
    read_size = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_size < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }

    // Null-terminate the buffer to make it a string
    buffer[read_size] = '\0';
    printf("Request received:\n%s\n", buffer);

    // Prepare the HTML response
    const char *response_body = "<html><head><title>Curious C Server</title></head>"
                                "<body><h1>Welcome to the Curious C Server!</h1>"
                                "<p>Here's a fun little secret!</p><button onclick=\"alert('Hello, curious visitor!')\">Click me!</button>"
                                "</body></html>";

    char response[BUFFER_SIZE];
    sprintf(response, "HTTP/1.1 200 OK\r\n"
                      "Content-Type: text/html\r\n"
                      "Content-Length: %zu\r\n"
                      "Connection: close\r\n"
                      "\r\n"
                      "%s", strlen(response_body), response_body);

    // Send the response back to the client
    send(client_socket, response, strlen(response), 0);
    printf("Response sent.\n");

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Could not create socket");
        return EXIT_FAILURE;
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any address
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

    printf("Curious C Server running on port %d\n", PORT);

    // Server loop
    while (1) {
        printf("Waiting for a new connection...\n");
        
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue; // Move on to the next connection attempt
        }

        printf("Connection established!\n");
        handle_client(client_socket); // Handle the client's request
    }

    // Close the server socket (this won't be reached in the current infinite loop)
    close(server_socket);
    return EXIT_SUCCESS;
}