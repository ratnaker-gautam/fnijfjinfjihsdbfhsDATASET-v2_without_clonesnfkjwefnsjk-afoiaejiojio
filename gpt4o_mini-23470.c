//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char method[16], url[256], version[16];
    char host[256], path[256];
    
    // Clear buffer
    memset(buffer, 0, sizeof(buffer));

    // Read request from client
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }
    
    // Parse the HTTP request line
    sscanf(buffer, "%s %s %s", method, url, version);
    printf("Request received: %s %s %s\n", method, url, version);
    
    // Extract host and path from URL
    if (strncmp(url, "http://", 7) == 0) {
        strcpy(path, strchr(url + 7, '/')); // Get the path after the host
        strncpy(host, url + 7, strcspn(url + 7, "/")); // Get the host
        host[strcspn(url + 7, "/")] = '\0'; // Null-terminate the host
    } else {
        fprintf(stderr, "Only HTTP requests supported!\n");
        close(client_socket);
        return;
    }

    // Connect to the actual server
    int server_socket;
    struct sockaddr_in server_addr;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        close(client_socket);
        return;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr(host);

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Forward the request to the server
    write(server_socket, buffer, bytes_read);

    // Read the response from the server
    while ((bytes_read = read(server_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate buffer
        // Send response back to the client
        write(client_socket, buffer, bytes_read);
    }

    // Close the sockets
    close(server_socket);
    close(client_socket);
    printf("Client connection closed.\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy Server running on port %d...\n", PORT);

    while (1) {
        // Accept a client connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Connection accepted.\n");

        // Handle the client request in a separate function
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}