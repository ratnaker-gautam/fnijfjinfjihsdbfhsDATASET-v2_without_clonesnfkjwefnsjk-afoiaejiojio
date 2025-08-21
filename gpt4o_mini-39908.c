//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 4096
#define BACKLOG 10

void *handle_client(void *client_socket);
void forward_request(int client_socket, const char *hostname, int port, const char *buffer);
void parse_http_request(const char *request, char *hostname, int *port, char *path);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    pthread_t tid;

    // Create a TCP socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Proxy server running on port %d...\n", PORT);

    while (1) {
        addr_size = sizeof(client_addr);
        // Accept incoming client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a thread to handle the client request
        if (pthread_create(&tid, NULL, handle_client, (void *)(long)client_socket) != 0) {
            perror("Thread creation failed");
        }
    }

    // Close the server socket
    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (long)client_socket;
    char buffer[BUFFER_SIZE];
    char hostname[256], path[256];
    int port;

    // Read the client's HTTP request
    ssize_t bytes_read = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (bytes_read < 0) {
        perror("Read error");
        close(sock);
        return NULL;
    }

    // Null terminate the received data
    buffer[bytes_read] = '\0';

    // Parse the HTTP request to extract hostname, port, and path
    parse_http_request(buffer, hostname, &port, path);
    printf("Forwarding request to %s:%d%s\n", hostname, port, path);

    // Forward the request to the actual server
    forward_request(sock, hostname, port, buffer);

    // Close the client socket after finishing
    close(sock);
    return NULL;
}

void parse_http_request(const char *request, char *hostname, int *port, char *path) {
    // Extract the hostname, port and path from the request
    sscanf(request, "GET http://%255[^:]:%d%255[^\n]", hostname, port, path);
    if (*port == 0) {
        *port = 80; // Default port for HTTP
    }
}

void forward_request(int client_socket, const char *hostname, int port, const char *buffer) {
    int server_socket;
    struct sockaddr_in server_addr;
    char response[BUFFER_SIZE];
    ssize_t bytes_write, bytes_read;

    // Create a socket to connect to the destination server
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket to server creation failed");
        return;
    }

    // Setup server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(hostname);

    // Connect to the server
    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(server_socket);
        return;
    }

    // Send the HTTP request to the server
    bytes_write = send(server_socket, buffer, strlen(buffer), 0);
    
    // Read the server's response
    while ((bytes_read = recv(server_socket, response, sizeof(response) - 1, 0)) > 0) {
        response[bytes_read] = '\0';
        send(client_socket, response, bytes_read, 0);
    }

    // Close the server socket
    close(server_socket);
}