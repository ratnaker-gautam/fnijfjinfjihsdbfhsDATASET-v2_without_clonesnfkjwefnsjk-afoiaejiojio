//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void *handle_client(void *client_socket);
void error(const char *msg);
int is_http_request(char *buffer);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    // The world as we knew it has crumbled. A signal still broadcasts...
    printf("In the ashes of civilization, we resurrect the HTTP Proxy...\n");

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) error("Error opening socket");

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) 
        error("Binding Failed");

    // Listen
    listen(server_socket, 5);
    printf("Listening for survivors on port %d...\n", PORT);
    
    while (1) {
        printf("Awaiting connection in the desolate wasteland...\n");
        
        // Accept connection from an incoming client
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) error("Accept Failed");

        printf("A weary wanderer has arrived. Handling their request...\n");
        
        // Handle the client in a separate thread or process (simple handling here)
        handle_client((void *)(long)client_socket);
    }

    close(server_socket);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (long)client_socket;
    char buffer[BUFFER_SIZE], request_line[BUFFER_SIZE];
    int read_size;

    // Read the request from the client
    read_size = read(sock, buffer, BUFFER_SIZE - 1);
    if (read_size <= 0) {
        close(sock);
        return NULL;
    }
    buffer[read_size] = '\0';

    // Check if it's a valid HTTP request
    if (!is_http_request(buffer)) {
        printf("Malformed request from the wanderer...\n");
        write(sock, "HTTP/1.1 400 Bad Request\r\n\r\n", 30);
        close(sock);
        return NULL;
    }

    // Extract the first line of the request
    sscanf(buffer, "%[^\r\n]", request_line);
    printf("Received request: %s\n", request_line);
    
    // Simple parsing of the request line
    char method[8], url[256];
    sscanf(request_line, "%s %s", method, url);
    
    // Proxy the request to the destination
    int server_sock;
    struct sockaddr_in server_addr;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) error("Could not create socket");

    // Server's address configuration
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);  // assuming HTTP

    // Convert URL to IP (mocking a simple resolvable IP)
    server_addr.sin_addr.s_addr = inet_addr("93.184.216.34"); // Example.com

    // Connect to the server
    if (connect(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Could not connect to the requested server");
    }

    // Forward the request to the actual server
    write(server_sock, buffer, read_size);
    
    // Read the response
    while ((read_size = read(server_sock, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[read_size] = '\0';
        write(sock, buffer, read_size);
    }

    // Close the sockets
    close(server_sock);
    close(sock);
    printf("Farewell, traveler! Proxying completed in this desolate realm...\n");
    return NULL;
}

int is_http_request(char *buffer) {
    return (strstr(buffer, "HTTP/") != NULL);
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}