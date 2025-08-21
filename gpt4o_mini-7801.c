//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_sock) {
    char buffer[BUFFER_SIZE];
    char method[10], url[256], version[10];
    char host[256];
    char *request_line, *file_server_host;
    int read_size;

    // Clear the buffer
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read client request
    read_size = read(client_sock, buffer, BUFFER_SIZE);

    if (read_size < 0) {
        error("Read failed");
    }
    
    // Parse the request line
    request_line = strtok(buffer, "\r\n");
    if (sscanf(request_line, "%s %s %s", method, url, version) != 3) {
        write(client_sock, "HTTP/1.1 400 Bad Request\r\n\r\n", 31);
        close(client_sock);
        return;
    }

    // Find host in the request
    char *host_start = strstr(buffer, "Host: ");
    if (host_start != NULL) {
        sscanf(host_start + 6, "%s", host);
    } else {
        write(client_sock, "HTTP/1.1 400 Bad Request\r\n\r\n", 31);
        close(client_sock);
        return;
    }

    // Print incoming request
    printf("Request: %s %s %s\n", method, url, version);
    printf("Host: %s\n", host);
    
    // Create the target server on port 80
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Socket creation failed");
    }
    
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(80);
    server_address.sin_addr.s_addr = inet_addr(host); // IP address of the target server

    // Connect to the target server
    if (connect(server_sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        error("Connection to server failed");
    }

    // Forward the request to the target server
    write(server_sock, buffer, read_size);
    printf("Forwarding request to %s\n", host);

    // Clear the buffer for the response
    memset(buffer, 0, BUFFER_SIZE);
    
    // Read the response from the target server
    while ((read_size = read(server_sock, buffer, BUFFER_SIZE)) > 0) {
        // Send response back to the client
        write(client_sock, buffer, read_size);
        memset(buffer, 0, BUFFER_SIZE);
    }

    // Closing sockets
    close(server_sock);
    close(client_sock);
    printf("Connection closed for %s\n", host);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_address, client_address;
    socklen_t client_addr_len = sizeof(client_address);
    
    // Create socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        error("Socket creation failed");
    }
    
    // Binding
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    
    if (bind(server_sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        error("Binding failed");
    }

    // Listening
    if (listen(server_sock, 5) < 0) {
        error("Listening failed");
    }

    printf("Proxy server listening on port %d...\n", PORT);

    // Accepting clients
    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_address, &client_addr_len);
        if (client_sock < 0) {
            error("Accept failed");
        }
        printf("Accepted connection from client.\n");
        
        // Handle the client in a new function
        handle_client(client_sock);
    }

    return 0;
}