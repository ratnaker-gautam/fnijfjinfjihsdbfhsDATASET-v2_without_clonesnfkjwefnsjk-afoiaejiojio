//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUF_SIZE];
    int n;

    // Greet the client
    const char *greeting = "Welcome to the Chat Server! Type 'exit' to leave.\n";
    send(client_socket, greeting, strlen(greeting), 0);

    while ((n = recv(client_socket, buffer, BUF_SIZE, 0)) > 0) {
        buffer[n] = '\0'; // Null-terminate buffer
        printf("Client: %s", buffer);

        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client disconnected.\n");
            break;
        }
        
        // Echo the message back
        send(client_socket, buffer, n, 0);
    }
    
    close(client_socket);
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind error");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen error");
        exit(EXIT_FAILURE);
    }

    printf("Chat Server is running on port %d...\n", PORT);

    // Accepting clients in a loop
    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
            printf("New client connected!\n");

            // Fork to handle each client in a new process
            if (fork() == 0) {
                // Child process
                close(server_fd); // Close server socket in child
                handle_client(client_socket);
                exit(0); // Exit child process
            }
            close(client_socket); // Parent process closes the socket
        }
    }

    return 0;
}