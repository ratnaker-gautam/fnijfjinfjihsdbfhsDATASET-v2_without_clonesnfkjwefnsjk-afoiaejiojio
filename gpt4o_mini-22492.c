//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 993
#define BUFFER_SIZE 1024

void handleClient(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received;

    // Welcome message
    const char *welcome_message = "Welcome to the Imaginative C Email Client!\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);
    
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break; // Client disconnected or error
        }

        printf("Client: %s\n", buffer);

        // Process commands
        if (strncmp(buffer, "SEND", 4) == 0) {
            char *recipient = strtok(buffer + 5, " ");
            char *message = strtok(NULL, "");

            if (recipient && message) {
                // Simulating sending the email
                printf("Sending email to %s: %s\n", recipient, message);
                const char *confirmation = "Email sent successfully!\n";
                send(client_socket, confirmation, strlen(confirmation), 0);
            } else {
                const char *error = "Invalid SEND command format. Usage: SEND <recipient> <message>\n";
                send(client_socket, error, strlen(error), 0);
            }
        }
        else if (strncmp(buffer, "QUIT", 4) == 0) {
            const char *goodbye_message = "Goodbye! Thanks for using the Imaginative C Email Client!\n";
            send(client_socket, goodbye_message, strlen(goodbye_message), 0);
            break;
        } else {
            const char *unknown_command = "Unknown command. Available commands: SEND, QUIT\n";
            send(client_socket, unknown_command, strlen(unknown_command), 0);
        }
    }
    
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept a new client
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected: %d\n", client_socket);
        
        // Handle client in new function
        handleClient(client_socket);
    }

    close(server_socket);
    return 0;
}