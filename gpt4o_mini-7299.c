//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 8192

void handle_client(int client_socket);
void parse_http_request(char *buffer, char *method, char *url);
void forward_request(int server_socket, char *request);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Creating socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting socket options
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    // Configuring server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Proxy Server running on port %d\n", PORT);

    while (1) {
        // Accepting client connections
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            perror("Client connection failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        // Handle client requests
        handle_client(client_socket);
    }

    // Closing server socket
    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char method[10], url[255];

    // Read the client's request
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Read error");
        close(client_socket);
        return;
    }
    buffer[bytes_read] = '\0';

    // Parsing the HTTP request
    parse_http_request(buffer, method, url);

    // Opening a connection to the actual server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // Assuming HTTP port
    inet_pton(AF_INET, url, &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Could not connect to server");
        write(client_socket, "HTTP/1.1 502 Bad Gateway\r\n\r\n", 30);
        close(client_socket);
        return;
    }

    // Forwarding the request to the real server
    forward_request(server_socket, buffer);

    // Cleanup
    close(server_socket);
    close(client_socket);
}

void parse_http_request(char *buffer, char *method, char *url) {
    sscanf(buffer, "%s %s", method, url);
    // URL parsing can be extended if needed to extract hostname, etc.
}

void forward_request(int server_socket, char *request) {
    char buffer[BUFFER_SIZE];
    int bytes_sent = send(server_socket, request, strlen(request), 0);
    if (bytes_sent <= 0) {
        perror("Error sending request to server");
        return;
    }

    // Receiving the response from the server
    int bytes_received;
    while ((bytes_received = recv(server_socket, buffer, sizeof(buffer)-1, 0)) > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate the buffer
        // Forward the response back to the client
        write(server_socket, buffer, bytes_received);
    }
    
    if (bytes_received < 0) {
        perror("Error receiving response from server");
    }
}