//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    
    // Read the request into the buffer
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Read Error");
        close(client_socket);
        return;
    }
    buffer[bytes_read] = '\0';  // Null-terminate the buffer

    // Log the request
    printf("Received request:\n%s\n", buffer);

    // Parse the request method and URL
    char method[16], url[1024];
    sscanf(buffer, "%s %s", method, url);
    
    // Create a simple HTML response
    const char *header = "HTTP/1.1 200 OK\r\n"
                         "Content-Type: text/html\r\n"
                         "Connection: close\r\n"
                         "\r\n";
    
    const char *body = "<html><body><h1>Hello from Simple C HTTP Server!</h1></body></html>";
    
    // Send the response back to the client
    write(client_socket, header, strlen(header));
    write(client_socket, body, strlen(body));

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket Creation Error");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind Error");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Prepare for listening for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen Error");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Server is running on port %d. Waiting for connections...\n", PORT);

    // Server loop to accept connections
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Accept Error");
            continue; // Continue to the next loop iteration
        }

        // Handle the client's request
        handle_request(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}