//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE \
"HTTP/1.1 200 OK\r\n" \
"Content-Type: text/html\r\n" \
"Connection: close\r\n" \
"\r\n" \
"<html><body><h1>Welcome to the Shape-Shifting Web Server!</h1>" \
"<p>Your request has been received and processed.</p></body></html>"

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    
    // Read the input from the client
    read(client_socket, buffer, sizeof(buffer) - 1);
    printf("Received request:\n%s\n", buffer);

    // Prepare the HTTP response
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), RESPONSE_TEMPLATE);

    // Send the response to the client
    write(client_socket, response, strlen(response));
    printf("Response sent.\n");

    // Close the socket
    close(client_socket);
}

int create_server_socket() {
    int server_socket;
    struct sockaddr_in server_addr;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;  // Listen on all available interfaces
    server_addr.sin_port = htons(PORT);          // Set port number

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d...\n", PORT);
    return server_socket;
}

void run_server() {
    int server_socket = create_server_socket();
    int client_socket;
    struct sockaddr_in client_addr;
    socklen_t client_addr_length = sizeof(client_addr);

    while (1) {
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_length)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Close server socket (optional: code will likely never reach this due to infinite loop)
    close(server_socket);
}

int main() {
    run_server();
    return 0;
}