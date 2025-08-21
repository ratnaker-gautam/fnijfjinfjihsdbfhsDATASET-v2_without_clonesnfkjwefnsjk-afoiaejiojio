//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: shape shifting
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
    memset(buffer, 0, sizeof(buffer));
    
    // Read request from client
    int received_bytes = read(client_socket, buffer, sizeof(buffer) - 1);
    if (received_bytes < 0) {
        perror("Failed to read from client");
        close(client_socket);
        return;
    }
    
    // Parse the HTTP request
    char method[10], url[256], version[10];
    sscanf(buffer, "%s %s %s", method, url, version);
    
    // Display the request
    printf("Received request: %s %s %s\n", method, url, version);
    
    // If method is GET, proceed
    if (strcasecmp(method, "GET") == 0) {
        // Extract the host from URL
        char host[256];
        sscanf(url, "http://%255[^:/]", host);
        
        // Create socket to communicate with the server
        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket < 0) {
            perror("Failed to create socket");
            close(client_socket);
            return;
        }
        
        // Set server address
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(80);
        server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // This is example.com; replace it as needed
        
        // Connect to the server
        if (connect(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
            perror("Failed to connect to server");
            close(client_socket);
            close(server_socket);
            return;
        }
        
        // Forward HTTP request to the server
        write(server_socket, buffer, received_bytes);

        // Receive response from the server
        while ((received_bytes = read(server_socket, buffer, sizeof(buffer))) > 0) {
            // Send the response back to the client
            write(client_socket, buffer, received_bytes);
        }

        // Close server socket
        close(server_socket);
    } else {
        // Respond with method not allowed
        const char *response = "HTTP/1.1 405 Method Not Allowed\r\n\r\n";
        write(client_socket, response, strlen(response));
    }

    // Close client socket
    close(client_socket);
}

int main() {
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }
    
    // Set proxy address
    struct sockaddr_in proxy_addr;
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    
    // Bind the socket
    if (bind(proxy_socket, (struct sockaddr*)&proxy_addr, sizeof(proxy_addr)) < 0) {
        perror("Failed to bind socket");
        close(proxy_socket);
        return 1;
    }

    // Start listening
    if (listen(proxy_socket, 10) < 0) {
        perror("Failed to listen");
        close(proxy_socket);
        return 1;
    }
    
    printf("Simple HTTP Proxy Server is running on port %d\n", PORT);
    
    while (1) {
        // Accept a client connection
        int client_socket = accept(proxy_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }
        
        // Handle the client in a separate function
        handle_client(client_socket);
    }

    // Close the proxy socket
    close(proxy_socket);
    
    return 0;
}