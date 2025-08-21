//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond_to_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer) - 1);

    // Basic HTTP response structure
    const char *header_format = "HTTP/1.1 %d %s\r\nContent-Length: %lu\r\nContent-Type: text/html\r\n\r\n";
    const char *response_body = "<html><head><title>Simple Web Server</title></head>"
                                "<body><h1>Welcome to the Simple Web Server</h1>"
                                "<p>This is a basic implementation of a web server in C.</p>"
                                "</body></html>";

    // Log the request (for debug purposes)
    printf("Received request:\n%s\n", buffer);

    if (strncmp(buffer, "GET / HTTP/1.1", 14) == 0) {
        // Respond to a GET request for the root
        char response[BUFFER_SIZE];
        int response_size = snprintf(response, sizeof(response), header_format, 200, "OK", strlen(response_body));
        send(client_socket, response, response_size, 0);
        send(client_socket, response_body, strlen(response_body), 0);
    } else {
        // Handle unknown routes
        char response[BUFFER_SIZE];
        const char *not_found_body = "<html><body><h1>404 Not Found</h1></body></html>";
        int not_found_size = snprintf(response, sizeof(response), header_format, 404, "Not Found", strlen(not_found_body));
        send(client_socket, response, not_found_size, 0);
        send(client_socket, not_found_body, strlen(not_found_body), 0);
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the desired address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // continue to the next iteration if accept fails
        }

        // Handle the client request
        respond_to_client(client_socket);
    }

    // Cleanup and close the server socket (not reachable in this example)
    close(server_socket);
    return 0;
}