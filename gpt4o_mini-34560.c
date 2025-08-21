//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_socket);
void forward_request(int client_socket, char *host, int port, char *request);
void error_exit(const char *msg);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error_exit("Socket creation failed");
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_exit("Binding failed");
    }

    // Start listening
    if (listen(server_socket, 10) < 0) {
        error_exit("Listening failed");
    }

    printf("Simple HTTP Proxy Server running on port %d\n", PORT);

    while (1) {
        // Accept incoming client connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Client connection failed");
            continue;
        }

        // Handle each client request in a new process
        if (fork() == 0) {
            close(server_socket); // Child process only needs client socket
            handle_client(client_socket);
            close(client_socket);
            exit(0);
        }
        close(client_socket); // Parent process closes client socket
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    
    // Read client request
    bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Read error");
        return;
    }
    buffer[bytes_read] = '\0'; // Null-terminate the string

    // Parse the request to get hostname and port
    char method[16], host[256], path[256];
    int port = 80;
    sscanf(buffer, "%s http://%[^:/]:%d/%s", method, host, &port, path);
    
    char request[BUFFER_SIZE];
    snprintf(request, sizeof(request), "%s /%s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", method, path, host);

    // Forward request to the intended host
    forward_request(client_socket, host, port, request);
}

void forward_request(int client_socket, char *host, int port, char *request) {
    int server_socket;
    struct sockaddr_in server_addr;

    // Create socket to connect to the target server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        return;
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    
    // Convert and set host address
    struct in_addr addr;
    if (inet_pton(AF_INET, host, &addr) <= 0) {
        perror("Invalid host address");
        close(server_socket);
        return;
    }
    server_addr.sin_addr = addr;

    // Connect to the target server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection to server failed");
        close(server_socket);
        return;
    }

    // Send the request to the server
    write(server_socket, request, strlen(request));

    char response[BUFFER_SIZE];
    ssize_t bytes_read;
   
    // Read the response from the target server and forward it back to the client
    while ((bytes_read = read(server_socket, response, BUFFER_SIZE - 1)) > 0) {
        response[bytes_read] = '\0'; 
        write(client_socket, response, bytes_read);
    }

    // Clean up sockets
    close(server_socket);
}

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}