//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        printf("Received: %s", buffer);
        send(client_socket, buffer, bytes_read, 0); // Echo back the received message
    }

    if (bytes_read == -1) {
        perror("read");
    }

    close(client_socket);
    printf("Closed connection with client\n");
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections from any IP address
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, BACKLOG) == -1) {
        perror("listen");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    // Main server loop to accept and handle clients
    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) == -1) {
            perror("accept");
            continue; // Accept another connection regardless of error
        }

        printf("Accepted connection from client\n");

        // Fork a new process to handle the client
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            close(client_socket);
            continue; // If fork failed, accept another connection
        }

        if (pid == 0) {
            // Inside child process
            close(server_socket); // Child does not need the listener
            handle_client(client_socket);
            exit(EXIT_SUCCESS); // End child process after handling
        } else {
            // Inside parent process
            close(client_socket); // Parent doesn't need client socket
        }
    }

    // Clean up
    close(server_socket);
    return 0;
}