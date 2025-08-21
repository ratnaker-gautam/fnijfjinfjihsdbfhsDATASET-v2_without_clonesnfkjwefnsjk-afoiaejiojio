//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_HEADER "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: "
#define RESPONSE_FOOTER "\n\n<!DOCTYPE html><html><body><h1>Hello, Curious Wanderer!</h1><p>This is a curious little server, crafted by the wonders of C!</p><p>Ask me anything, and I shall respond!</p></body></html>"

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read the client's request
    bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Failed to read from socket");
        close(client_socket);
        return;
    }

    // Null terminate the buffer to treat it as a string
    buffer[bytes_read] = '\0';
    printf("Received request:\n%s\n", buffer);

    // Crafting the response
    char response[BUFFER_SIZE];
    int response_length = strlen(RESPONSE_FOOTER);
    snprintf(response, sizeof(response), "%s%d%s", RESPONSE_HEADER, response_length, RESPONSE_FOOTER);
    
    // Send the response
    write(client_socket, response, strlen(response));

    // Close the socket for this client
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("🌍 Curious Web Server is running on port %d\n", PORT);
    
    while (1) {
        printf("✨ Waiting for a curious user...\n");
        
        // Accept an incoming connection
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }
        
        printf("📩 Connected to a curious user!\n");
        handle_client(client_socket);
        printf("🌈 Sent a wondrous reply and closed the connection.\n");
    }

    // Clean up and close the main server socket (not reached due to infinite loop)
    close(server_fd);
    return 0;
}