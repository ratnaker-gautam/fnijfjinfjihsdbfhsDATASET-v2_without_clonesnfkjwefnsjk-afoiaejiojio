//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void start_server() {
    int server_fd, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);
    addr_size = sizeof(client_addr);
    
    // Accept loop
    while (1) {
        // Accept connection from client
        if ((client_sock = accept(server_fd, (struct sockaddr*)&client_addr, &addr_size)) < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Client connected.\n");

        // Communication loop
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            ssize_t bytes_read = read(client_sock, buffer, sizeof(buffer));
            if (bytes_read <= 0) {
                printf("Client disconnected or read error.\n");
                close(client_sock);
                break;
            }

            printf("Received from client: %s\n", buffer);
            write(client_sock, buffer, bytes_read); // Echo the message
        }
    }

    // Close the server socket (unreachable code in this example)
    close(server_fd);
}

int main() {
    start_server();
    return 0;
}