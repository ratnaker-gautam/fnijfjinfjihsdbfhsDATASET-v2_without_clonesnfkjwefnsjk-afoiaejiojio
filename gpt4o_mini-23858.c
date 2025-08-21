//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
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
    memset(buffer, 0, BUFFER_SIZE);
    
    // Step 1: Read the HTTP request from the client
    ssize_t bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Failed to read request");
        close(client_socket);
        return;
    }

    // Print the received request
    printf("Request:\n%s", buffer);

    // Parsing the request to find the target server and port
    char method[10], host[100], path[100];
    int port = 80; // default HTTP port
    sscanf(buffer, "%s http://%99[^:/]:%d/%99[^\n]", method, host, &port, path);
    
    // Step 2: Create a socket for the remote server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        close(client_socket);
        return;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &server_addr.sin_addr);

    // Step 3: Connect to the remote server
    if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(client_socket);
        close(server_socket);
        return;
    }

    // Step 4: Forward the client's request to the remote server
    write(server_socket, buffer, bytes_read);

    // Step 5: Read the response from the remote server
    memset(buffer, 0, BUFFER_SIZE);
    while ((bytes_read = read(server_socket, buffer, BUFFER_SIZE - 1)) > 0) {
        // Step 6: Send the server's response back to the client
        write(client_socket, buffer, bytes_read);
        memset(buffer, 0, BUFFER_SIZE);
    }

    // Clean up sockets
    close(server_socket);
    close(client_socket);
}

int main() {
    printf("Starting HTTP Proxy on port %d...\n", PORT);
    
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    proxy_addr.sin_port = htons(PORT);

    // Step 7: Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Failed to bind socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Step 8: Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Failed to listen on socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Step 9: Accept a connection from a client
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue; // Continue accepting other connections
        }

        // Handle the client connection in a separate function
        handle_client(client_socket);
    }

    // Clean up the server socket (will never reach here since we have an infinite loop)
    close(server_socket);
    return 0;
}