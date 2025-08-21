//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int client_sockets[MAX_CLIENTS];
int client_count = 0;

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';
        printf("Client: %s", buffer);
        if (strstr(buffer, "exit") != NULL) {
            printf("Client requested to exit.\n");
            break;
        }
        // Echoes back to client
        write(client_socket, buffer, bytes_read);
    }

    close(client_socket);
}

void signal_handler(int signum) {
    printf("\nServer shutting down...\n");
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] > 0) {
            close(client_sockets[i]);
        }
    }
    exit(0);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);

    // Register signal handler for graceful shutdown
    signal(SIGINT, signal_handler);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server started. Listening on port %d...\n", PORT);

    // Server loop
    while (1) {
        // Accept new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = new_socket;
            printf("New client connected. Current number of clients: %d\n", client_count);
        } else {
            printf("Max clients reached. Connection refused.\n");
            close(new_socket);
            continue;
        }

        // Handle client in separate process
        if (fork() == 0) {
            // In child process
            close(server_fd);  // Close the listening socket in child process
            handle_client(new_socket);
            exit(0);
        } else {
            // In parent process
            close(new_socket);  // Close the new socket in parent process
        }
    }

    return 0;
}