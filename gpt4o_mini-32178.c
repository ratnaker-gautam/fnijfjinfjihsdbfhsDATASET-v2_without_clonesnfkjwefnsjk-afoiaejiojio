//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void cyberpunk_style(char *message) {
    printf("\033[1;36m"); // Set text color to cyan
    printf("[~] %s\n", message);
    printf("\033[0m"); // Reset text color
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Communicate with the client until they disconnect
    while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        cyberpunk_style(buffer); // Print the message in cyberpunk style

        // Echo the message back
        send(client_socket, buffer, bytes_read, 0);
    }

    // Close the socket when done
    close(client_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("[-] Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("[-] Setsockopt failed");
        exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("[-] Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("[-] Listen failed");
        exit(EXIT_FAILURE);
    }

    cyberpunk_style("Server is ready... Awaiting connections in the neon-lit darkness...");

    // Accept incoming connections
    while (1) {
        printf("\033[1;32m[+] Waiting for new connection...\n\033[0m");
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("[-] Accept failed");
            exit(EXIT_FAILURE);
        }

        cyberpunk_style("A rogue data-viper has connected!");
        
        // Spawn a new thread for the client
        if (!fork()) {
            close(server_fd); // Child process doesn't need this listening socket
            handle_client(new_socket);
            cyberpunk_style("The data-viper has disconnected. Goodbye!");
            exit(0);
        }
        // Parent process closes connected socket
        close(new_socket);
    }

    return 0;
}