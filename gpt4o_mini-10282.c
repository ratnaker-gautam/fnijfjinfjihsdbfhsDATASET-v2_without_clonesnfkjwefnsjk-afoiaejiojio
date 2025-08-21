//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_connection(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Shock the client with a welcome message!
    const char* welcome_msg = "😱 Welcome to the SHOCKING Server! 😱\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    // Keep the connection alive to hear from the shocked clients
    while ((bytes_read = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received data
        printf("Shocking! Received: %s\n", buffer);

        // Echo the received message back with a twist
        char shocking_buffer[BUFFER_SIZE + 50];
        snprintf(shocking_buffer, sizeof(shocking_buffer), "😲 You said: %s. That's so shocking! 😲", buffer);
        
        send(client_socket, shocking_buffer, strlen(shocking_buffer), 0);
    }

    // Check if the connection was closed
    if (bytes_read == 0) {
        printf("😮 Client disconnected!\n");
    } else if (bytes_read < 0) {
        perror("recv failed");
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }
    printf("🛠️ Socket created! 🛠️\n");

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
    printf("🔗 Successfully bound the socket to port %d! 🔗\n", PORT);

    // Start listening for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("👂 Server is listening for incoming connections... 👂\n");

    // Accept and handle incoming connections
    while (1) {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }
        printf("✨ A shocked client has connected! ✨\n");

        // Handle connection in a separate function
        handle_connection(client_socket);
    }

    // Close the server socket (won't reach here in this infinite loop)
    close(server_socket);
    return 0;
}