//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

// Function prototypes
void handle_client(int client_socket);
void revoke_permission(const char* ip_address);
void log_event(const char* ip_address, const char* action);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Creating socket file descriptor
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Preparing the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Firewall server is running on port %d...\n", PORT);

    while (1) {
        // Accepting a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Log the new connection
        char ip_address[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip_address, sizeof(ip_address));
        log_event(ip_address, "Connection Established");

        // Handle client in a new process
        if (fork() == 0) {
            // In the child process
            close(server_socket);
            handle_client(client_socket);
            exit(0);
        }
        // In the parent process
        close(client_socket);
    }

    close(server_socket);
    return 0;
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE] = {0};
    const char* deny_message = "Access Denied: Your IP is restricted.\n";
    const char* allow_message = "Welcome! Your connection is secure.\n";

    // Share a welcoming and information message with the client
    send(client_socket, allow_message, strlen(allow_message), 0);

    // Read messages from the client
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = read(client_socket, buffer, BUFFER_SIZE - 1);
        if (bytes_read <= 0) {
            // Client disconnected
            break;
        }

        // Logging received message
        buffer[bytes_read] = '\0';
        printf("Received from client: %s", buffer);

        // Implementing a simple rule for replying - Here just conditions for demo purpose
        if (strstr(buffer, "block") != NULL) {
            char ip_address[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &((struct sockaddr_in *)&(client_socket))->sin_addr, ip_address, sizeof(ip_address));
            revoke_permission(ip_address);
            send(client_socket, deny_message, strlen(deny_message), 0);
            break; // Disconnect after denying
        } else {
            send(client_socket, buffer, bytes_read, 0);
        }
    }

    close(client_socket);
    printf("Client disconnected\n");
}

void revoke_permission(const char* ip_address) {
    // Log the revocation of permission
    log_event(ip_address, "Revoked Access");
}

void log_event(const char* ip_address, const char* action) {
    // Simple logging to console (could be extended to file logging)
    printf("[LOG] %s: %s\n", ip_address, action);
}