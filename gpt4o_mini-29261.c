//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// A function to handle communication with the client
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send a greeting message to the client
    const char *greeting = "Welcome to the C Browser Plugin example!\n";
    send(client_socket, greeting, strlen(greeting), 0);

    // Main loop to read client messages
    while ((bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer

        // Echo the received message
        printf("Client: %s\n", buffer);

        // Transform the message into a puzzle
        for (int i = 0; i < bytes_read; i++) {
            // Simple puzzle transformation: Rotate characters by 1
            if (buffer[i] >= 'a' && buffer[i] <= 'z') {
                buffer[i] = (buffer[i] == 'z') ? 'a' : buffer[i] + 1;
            } else if (buffer[i] >= 'A' && buffer[i] <= 'Z') {
                buffer[i] = (buffer[i] == 'Z') ? 'A' : buffer[i] + 1;
            }
        }

        // Send back the transformed message as a response
        send(client_socket, buffer, bytes_read, 0);
    }

    // Closing client socket after communication
    close(client_socket);
}

// A function to set up the server
int setup_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Define server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_socket, 5);
    printf("Listening on port %d...\n", PORT);

    // Accept a client connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
    if (client_socket < 0) {
        perror("Client connection failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    return client_socket;
}

// Main function to run the plugin-like server
int main() {
    int client_socket = setup_server();
    handle_client(client_socket);
    return 0;
}