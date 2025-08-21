//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void send_response(int client_socket, const char *response_content) {
    char response[BUFFER_SIZE];
    int content_length = strlen(response_content);

    // Construct HTTP response
    sprintf(response, "HTTP/1.1 200 OK\r\n"
                      "Content-Type: text/html\r\n"
                      "Content-Length: %d\r\n"
                      "Connection: close\r\n"
                      "\r\n"
                      "%s", content_length, response_content);

    // Send HTTP response to the client
    send(client_socket, response, strlen(response), 0);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read the client's request
    bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Error reading from socket");
        close(client_socket);
        return;
    }
    buffer[bytes_read] = '\0'; // Null-terminate the request

    // Check for a GET request
    if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
        const char *response_content = 
            "<html><body style='text-align:center;'>"
            "<h1>🎉 Welcome to the Spectacular C Simple Web Server! 🎉</h1>"
            "<p>We're serving up joy and celebration!</p>"
            "<pre>💫💫💫💫💫💫💫💫💫💫💫💫💫</pre>"
            "<p>Refresh for more confetti!</p>"
            "<footer>Powered by C!</footer>"
            "</body></html>";

        send_response(client_socket, response_content);
    } else {
        const char *not_found_content = 
            "<html><body><h1>404 Not Found</h1></body></html>";
        send_response(client_socket, not_found_content);
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create a TCP socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Prepare the server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Allow connections from any address
    server_addr.sin_port = htons(PORT); // Set the port

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind socket");
        close(server_socket);
        return 1;
    }

    // Start listening for connections
    if (listen(server_socket, 5) < 0) {
        perror("Failed to listen on socket");
        close(server_socket);
        return 1;
    }

    printf("🎉🎉 Server is running on http://localhost:%d 🎉🎉\n", PORT);

    // Main loop to accept clients
    while (1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Failed to accept client connection");
            continue;
        }

        // Handle the client in a simple way
        handle_client(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}