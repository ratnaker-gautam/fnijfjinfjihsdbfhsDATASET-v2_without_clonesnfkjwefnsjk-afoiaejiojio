//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_handling("Socket creation failed");
    }
    
    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("Bind failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        error_handling("Listen failed");
    }
    printf("Server listening on port %d...\n", PORT);

    // Accept client connections in a loop
    while (1) {
        // Accept a client socket
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            error_handling("Accept failed");
        }
        
        printf("Connection established with client\n");

        // Handle data exchange with the client
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            bytes_read = read(client_fd, buffer, BUFFER_SIZE);
            if (bytes_read <= 0) {
                if (bytes_read < 0) {
                    error_handling("Read failed");
                }
                printf("Client disconnected\n");
                break;
            }
            printf("Received: %s", buffer);
            write(client_fd, buffer, bytes_read);  // Echo back the message
        }
        close(client_fd);  // Close the client socket
    }

    close(server_fd);  // Close the server socket
    return 0;
}