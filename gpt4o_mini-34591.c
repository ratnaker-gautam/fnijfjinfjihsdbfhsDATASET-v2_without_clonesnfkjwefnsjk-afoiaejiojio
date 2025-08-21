//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: multiplayer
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

    // Read the request from the client
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }
    
    // Null-terminate the buffer for safe reading
    buffer[bytes_read] = '\0';
    printf("Received request:\n%s\n", buffer);

    // Create the HTTP response
    const char *http_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: 153\r\n"
        "\r\n"
        "<html>\n"
        "<head><title>Multiplayer C Web Server</title></head>\n"
        "<body>\n"
        "<h1>Welcome to the Multiplayer C Web Server!</h1>\n"
        "<p>This server can handle multiple clients at the same time.</p>\n"
        "</body>\n"
        "</html>\n";
    
    // Send the HTTP response to the client
    write(client_socket, http_response, strlen(http_response));
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Set up the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind socket");
        close(server_socket);
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Failed to listen");
        close(server_socket);
        return 1;
    }

    printf("Server is running on http://localhost:%d\n", PORT);

    // Main loop to accept clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;  // Continue to accept next connection
        }

        // Fork a new process to handle the client
        if (fork() == 0) {
            // Child process
            close(server_socket); // Close the listening socket in the child
            handle_client(client_socket);
            exit(0); // End child process after serving the client
        } else {
            // Parent process
            close(client_socket); // Parent does not need this
        }
    }

    // Clean up (unreachable in current implementation)
    close(server_socket);
    return 0;
}