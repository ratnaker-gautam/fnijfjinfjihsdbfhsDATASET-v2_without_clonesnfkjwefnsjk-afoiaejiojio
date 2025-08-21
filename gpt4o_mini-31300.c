//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Function to handle client requests
void handleClient(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Read data from client
    while((bytes_read = read(client_socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the string

        // For demonstration, we'll just print incoming data
        printf("Received: %s\n", buffer);

        // Simple firewall: block certain commands (like "BLOCKED_COMMAND")
        if (strstr(buffer, "BLOCKED_COMMAND") != NULL) {
            printf("Blocked command from client.\n");
            const char *response = "Command blocked by firewall.";
            send(client_socket, response, strlen(response), 0);
            continue;
        }

        // Echo back the data to the client
        send(client_socket, buffer, bytes_read, 0);
    }

    // Close the client socket when done
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int opt = 1;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Listening on port %d...\n", PORT);

    // Main server loop
    while (1) {
        // Accept a new client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Accepted new connection.\n");

        // Handle the client in a separate function
        handleClient(client_socket);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}