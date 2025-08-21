//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_exit(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void setup_server(struct sockaddr_in *server_addr) {
    memset(server_addr, 0, sizeof(*server_addr));
    server_addr->sin_family = AF_INET;
    server_addr->sin_addr.s_addr = INADDR_ANY;
    server_addr->sin_port = htons(PORT);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the string
        printf("Received: %s\n", buffer);

        // Check for a specific command (e.g., "exit")
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client requested to close the connection.\n");
            break;
        }

        // Echo back the message
        if (write(client_socket, buffer, bytes_read) != bytes_read) {
            perror("Error sending response to client");
            break;
        }
    }

    if (bytes_read < 0) {
        perror("Error reading from client socket");
    }

    close(client_socket);
    printf("Client disconnected.\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error_exit("Failed to create socket");
    }
    printf("Socket created successfully.\n");

    setup_server(&server_addr);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(server_socket);
        error_exit("Failed to bind");
    }
    printf("Bonding done successfully.\n");

    if (listen(server_socket, 5) < 0) {
        close(server_socket);
        error_exit("Failed to listen");
    }
    printf("Server is listening on port %d\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Error accepting connection");
            continue; // move on to accept the next connection
        }

        printf("Client connected from %s:%d\n",
               inet_ntoa(client_addr.sin_addr),
               ntohs(client_addr.sin_port));

        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}