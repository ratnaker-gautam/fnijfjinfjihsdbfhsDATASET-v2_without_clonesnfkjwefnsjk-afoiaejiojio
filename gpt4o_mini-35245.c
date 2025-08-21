//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

// Function prototypes
void handleClient(int client_sock);
void processMessage(char *buffer);

int main() {
    int server_fd, client_sock, opt = 1;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Define server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((client_sock = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Handle client in a separate function
        handleClient(client_sock);
    }

    // Close the server socket (unreachable in this example)
    close(server_fd);
    return 0;
}

void handleClient(int client_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send a welcome message to the client
    const char *welcome_message = "Welcome to the TCP Server! Type your message:\n";
    send(client_sock, welcome_message, strlen(welcome_message), 0);

    while ((bytes_read = recv(client_sock, buffer, sizeof(buffer), 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("Received: %s", buffer); // Print received message

        // Process the message and send a response
        processMessage(buffer);
        send(client_sock, buffer, strlen(buffer), 0); // Send back modified message
    }

    if (bytes_read == 0) {
        printf("Client disconnected.\n");
    } else {
        perror("Recv failed");
    }

    // Close the client socket
    close(client_sock);
}

void processMessage(char *buffer) {
    // Simple message processing: convert to uppercase
    for (int i = 0; buffer[i] != '\0'; i++) {
        if (buffer[i] >= 'a' && buffer[i] <= 'z') {
            buffer[i] = buffer[i] - ('a' - 'A');
        }
    }
    // Append a response
    strcat(buffer, " - processed by server\n");
}