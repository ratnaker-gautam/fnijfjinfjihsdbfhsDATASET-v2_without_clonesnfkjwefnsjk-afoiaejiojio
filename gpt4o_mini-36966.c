//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_client(int client_sock);
void forward_request(int client_sock, const char *buffer);
void parse_request(const char *request, char *method, char *hostname, char *path);

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Set server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind socket
    if (bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }
    
    // Listen for client connections
    if (listen(server_sock, 5) < 0) {
        perror("Listen failed");
        close(server_sock);
        exit(EXIT_FAILURE);
    }
    
    printf("Proxy server listening on port %d...\n", PORT);

    while (1) {
        // Accept a client connection
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_len);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }
        
        // Handle the client in a new function
        handle_client(client_sock);
        
        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(server_sock);
    return 0;
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    
    // Read the client's request
    ssize_t bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        perror("Read failed");
        return;
    }

    // Null terminate the buffer to make it a string
    buffer[bytes_read] = '\0';
    
    // Forward the request
    forward_request(client_sock, buffer);
}

void forward_request(int client_sock, const char *buffer) {
    char method[10], hostname[100], path[100];
    parse_request(buffer, method, hostname, path);
    
    printf("Method: %s\n", method);
    printf("Hostname: %s\n", hostname);
    printf("Path: %s\n", path);

    // Make a connection to the remote server
    int remote_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (remote_sock < 0) {
        perror("Socket creation for remote server failed");
        return;
    }
    
    struct sockaddr_in remote_addr;
    remote_addr.sin_family = AF_INET;
    remote_addr.sin_port = htons(80); // HTTP port
    
    // Resolve the hostname
    remote_addr.sin_addr.s_addr = inet_addr(hostname);
    if (remote_addr.sin_addr.s_addr == INADDR_NONE) {
        perror("Invalid hostname");
        close(remote_sock);
        return;
    }
    
    // Connect to the remote server
    if (connect(remote_sock, (struct sockaddr*)&remote_addr, sizeof(remote_addr)) < 0) {
        perror("Connection to remote server failed");
        close(remote_sock);
        return;
    }
    
    // Forward the request to the remote server
    send(remote_sock, buffer, strlen(buffer), 0);
    
    // Receive the response from the remote server
    char response[BUFFER_SIZE];
    ssize_t bytes_received;
    while ((bytes_received = recv(remote_sock, response, BUFFER_SIZE - 1, 0)) > 0) {
        response[bytes_received] = '\0';
        send(client_sock, response, bytes_received, 0);
    }
    
    // Close the remote socket
    close(remote_sock);
}

void parse_request(const char *request, char *method, char *hostname, char *path) {
    sscanf(request, "%s %s", method, path);
    
    // Extract hostname from the path for the GET request
    char *pos = strstr(path, "://");
    if (pos) {
        pos += 3; // Move past "://"
        char *end = strchr(pos, '/');
        if (end) {
            strncpy(hostname, pos, end - pos);
            hostname[end - pos] = '\0';
        } else {
            strcpy(hostname, pos);
        }
    }
}