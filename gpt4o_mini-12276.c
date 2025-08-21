//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define DEFAULT_PORT 8080
#define DEFAULT_BACKLOG 5
#define DEFAULT_BUFFER_SIZE 1024

void configure_server(int *port, int *backlog, int *buffer_size) {
    // Allow user to configure server settings
    printf("Enter server port (default %d): ", DEFAULT_PORT);
    char input[6]; // Max 5 digits + terminator
    fgets(input, sizeof(input), stdin);
    if (strlen(input) > 1) {
        *port = atoi(input);
    }

    printf("Enter maximum number of clients (default %d): ", DEFAULT_BACKLOG);
    fgets(input, sizeof(input), stdin);
    if (strlen(input) > 1) {
        *backlog = atoi(input);
    }

    printf("Enter buffer size in bytes (default %d): ", DEFAULT_BUFFER_SIZE);
    fgets(input, sizeof(input), stdin);
    if (strlen(input) > 1) {
        *buffer_size = atoi(input);
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char *buffer;
    int port = DEFAULT_PORT, backlog = DEFAULT_BACKLOG, buffer_size = DEFAULT_BUFFER_SIZE;

    configure_server(&port, &backlog, &buffer_size);

    // Allocate buffer
    buffer = (char *)malloc(buffer_size);
    if (buffer == NULL) {
        perror("Failed to allocate buffer");
        exit(EXIT_FAILURE);
    }

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        free(buffer);
        exit(EXIT_FAILURE);
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        free(buffer);
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_fd, backlog) < 0) {
        perror("Listen failed");
        close(server_fd);
        free(buffer);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", port);

    // Accept loop
    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd < 0) {
            perror("Accept failed");
            break; // Break out of loop if accept fails
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Echo loop
        ssize_t bytes_read;
        while ((bytes_read = recv(client_fd, buffer, buffer_size, 0)) > 0) {
            printf("Received: %.*s", (int)bytes_read, buffer);
            send(client_fd, buffer, bytes_read, 0);
            printf("Sent: %.*s", (int)bytes_read, buffer);
        }

        if (bytes_read == 0) {
            printf("Client disconnected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        } else if (bytes_read < 0) {
            perror("Receive failed");
        }

        close(client_fd);
    }

    // Cleanup
    close(server_fd);
    free(buffer);

    return 0;
}