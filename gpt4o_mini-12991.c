//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10
#define HTML_HEADER "HTTP/1.1 200 OK\nContent-Type: text/html\n\n"
#define HTML_CONTENT "<html><head><title>Cyberpunk Web Server</title></head><body><h1>Welcome to the Cyberpunk Web Server!</h1><p>Embrace the neon glow of technology!</p></body></html>"

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int n = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (n < 0) {
        error("Error reading from client");
    }
    buffer[n] = '\0'; // Null-terminate the buffer for safe string handling

    printf("Request received:\n%s\n", buffer);

    // Respond with a simple HTML page
    write(client_socket, HTML_HEADER, strlen(HTML_HEADER));
    write(client_socket, HTML_CONTENT, strlen(HTML_CONTENT));
    
    // Closing the socket
    close(client_socket);
    printf("Client disconnected. Awaiting new connections...\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket");
    }

    // Zero out and fill the address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error binding socket");
    }

    // Listen for connections
    listen(server_socket, MAX_CONNECTIONS);
    printf("Cyberpunk Web Server is up and running on port %d. Awaiting smog-filled requests...\n", PORT);

    // Main loop to accept clients
    while (1) {
        // Accept a new client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Error on accept");
        }

        // Handle client request in a simple, non-threaded manner
        handle_client(client_socket);
    }

    // Close server socket (this line will never be reached)
    close(server_socket);
    return 0;
}