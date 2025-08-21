//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define HTTP_OK "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
#define HTTP_NOT_FOUND "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n"

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);

    if (bytes_read < 0) {
        perror("Failed to read from client socket");
        close(client_socket);
        return;
    }
    
    buffer[bytes_read] = '\0'; // Null terminate the buffer
    printf("Received request:\n%s\n", buffer);

    // Simple request parsing
    if (strncmp(buffer, "GET ", 4) == 0) {
        // Send a simple HTML page as response
        const char *response_body = "<html><body><h1>Hello, World!</h1><p>Welcome to my simple web server.</p></body></html>";
        char response[strlen(HTTP_OK) + strlen(response_body)];
        sprintf(response, "%s%s", HTTP_OK, response_body);
        
        // Send response
        write(client_socket, response, strlen(response));
    } else {
        // If the request was not GET, return 404
        const char *response_body = "<html><body><h1>404 Not Found</h1><p>The resource you are looking for does not exist.</p></body></html>";
        char response[strlen(HTTP_NOT_FOUND) + strlen(response_body)];
        sprintf(response, "%s%s", HTTP_NOT_FOUND, response_body);
        
        // Send response
        write(client_socket, response, strlen(response));
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error on binding");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    listen(server_socket, 5);
    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        client_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Error on accept");
            continue; // Continue to accept next connection
        }

        // Handle the client's request
        handle_request(client_socket);
    }

    // Close the server socket (unreachable code here)
    close(server_socket);
    return 0;
}