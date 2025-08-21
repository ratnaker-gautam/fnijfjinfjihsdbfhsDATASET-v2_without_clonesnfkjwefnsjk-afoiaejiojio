//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_greeting(int client_socket) {
    const char *response = "Hello! Welcome to the shape-shifting server!\n";
    send(client_socket, response, strlen(response), 0);
}

void handle_farewell(int client_socket) {
    const char *response = "Goodbye! Hope to see you again!\n";
    send(client_socket, response, strlen(response), 0);
}

void handle_reversal(int client_socket, char *message) {
    size_t len = strlen(message);
    char reversed_message[BUFFER_SIZE];
    for (size_t i = 0; i < len; i++) {
        reversed_message[i] = message[len - i - 1];
    }
    reversed_message[len] = '\0';
    send(client_socket, reversed_message, strlen(reversed_message), 0);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            close(server_socket);
            exit(EXIT_FAILURE);
        }

        printf("Client connected!\n");

        // Communicate with the client
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_read <= 0) {
                printf("Client disconnected or an error occurred.\n");
                break;
            }

            printf("Received: %s\n", buffer);
            buffer[strcspn(buffer, "\n")] = 0; // Strip newline character

            // Shape-shifting behavior based on commands
            if (strcmp(buffer, "hello") == 0) {
                handle_greeting(client_socket);
            } else if (strcmp(buffer, "bye") == 0) {
                handle_farewell(client_socket);
                break; // Exit the communication loop
            } else if (strncmp(buffer, "reverse ", 8) == 0) {
                handle_reversal(client_socket, buffer + 8);
            } else {
                const char *default_response = "Unknown command. Try 'hello', 'bye', or 'reverse <text>'\n";
                send(client_socket, default_response, strlen(default_response), 0);
            }
        }

        close(client_socket);
        printf("Client connection closed.\n");
    }

    close(server_socket);
    return 0;
}