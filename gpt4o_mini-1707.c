//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CONN 5
#define BUFFER_SIZE 1024

void handle_connection(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size;

    // Welcome message
    char *welcome_message = "Welcome to the C Firewall!\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    while ((read_size = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[read_size] = '\0'; // Null-terminate the received data

        // Log and display the received data
        printf("Received command: %s\n", buffer);

        // Simulate firewall rules
        if (strstr(buffer, "BLOCK_ME") != NULL) {
            char *block_message = "Blocked: Your command is not allowed by the firewall.\n";
            send(client_socket, block_message, strlen(block_message), 0);
            continue;
        }
        
        // Process other commands
        char response[BUFFER_SIZE];
        sprintf(response, "You sent: %s", buffer);
        send(client_socket, response, strlen(response), 0);
    }

    if (read_size == 0) {
        printf("Client disconnected\n");
    } else if (read_size == -1) {
        perror("recv failed");
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket Failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind Failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CONN) < 0) {
        perror("Listen Failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Firewall server running on port %d...\n", PORT);

    while (1) {
        // Accept a new connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept Failed");
            continue;
        }

        printf("New connection accepted\n");
        // Handle the client connection in a separate function
        handle_connection(client_socket);
    }

    // Close the server socket (unreachable code in this example)
    close(server_socket);
    return 0;
}