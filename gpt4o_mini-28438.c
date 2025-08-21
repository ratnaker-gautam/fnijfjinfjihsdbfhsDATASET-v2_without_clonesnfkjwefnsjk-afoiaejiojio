//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size = read(client_socket, buffer, sizeof(buffer) - 1);
    if (read_size < 0) {
        perror("Failed to read");
        close(client_socket);
        return;
    }
    
    buffer[read_size] = '\0'; // Null-terminate the buffer

    printf("Received Request:\n%s\n", buffer);

    // Prepare the HTTP response
    const char *response_header = "HTTP/1.1 200 OK\r\n"
                                  "Content-Type: text/html; charset=UTF-8\r\n"
                                  "Content-Length: %zu\r\n"
                                  "Connection: close\r\n\r\n";
    const char *response_body = "<html><body><h1>Hello, World!</h1></body></html>";
    char response[BUFFER_SIZE];

    // Format the response
    snprintf(response, sizeof(response), response_header, strlen(response_body));
    strncat(response, response_body, sizeof(response) - strlen(response) - 1);

    // Send the response
    if (send(client_socket, response, strlen(response), 0) < 0) {
        perror("Failed to send");
    }

    // Clean up
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t address_length = sizeof(client_address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Configure the server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("Socket binding failed");
        close(server_socket);
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Socket listening failed");
        close(server_socket);
        return 1;
    }

    printf("Server is running on http://127.0.0.1:%d\n", PORT);

    // Accepting client connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_address, &address_length);
        if (client_socket < 0) {
            perror("Client connection failed");
            continue; // Move to the next iteration
        }

        // Respond to the client
        respond(client_socket);
    }

    // Clean up
    close(server_socket);
    return 0;
}