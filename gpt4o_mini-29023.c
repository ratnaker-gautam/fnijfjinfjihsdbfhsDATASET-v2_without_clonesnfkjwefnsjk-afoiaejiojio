//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Receive the command from client
    bytes_read = read(new_socket, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0';

    if (strncmp(buffer, "GET", 3) == 0) {
        // File download request
        char *filename = buffer + 4;
        FILE *file = fopen(filename, "rb");
        if (file) {
            while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
                send(new_socket, buffer, bytes_read, 0);
            }
            fclose(file);
        } else {
            send(new_socket, "File not found", 15, 0);
        }
    } else if (strncmp(buffer, "PUT", 3) == 0) {
        // File upload request
        char *filename = buffer + 4;
        FILE *file = fopen(filename, "wb");
        if (file) {
            while ((bytes_read = read(new_socket, buffer, sizeof(buffer))) > 0) {
                fwrite(buffer, 1, bytes_read, file);
            }
            fclose(file);
            send(new_socket, "File uploaded successfully", 25, 0);
        } else {
            send(new_socket, "File upload failed", 19, 0);
        }
    }
    
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Failed to set socket options");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                                        (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the client in a new function
        handle_client(new_socket);
    }

    return 0;
}