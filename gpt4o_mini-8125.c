//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void handle_client(int client_socket);
void sigchld_handler(int signo);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any incoming address
    server_addr.sin_port = htons(PORT); // Port number

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for clients
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Handle child processes
    signal(SIGCHLD, sigchld_handler);

    printf("Chat server started on port %d...\n", PORT);

    while (1) {
        // Accept a client connection
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a new process for the incoming client
        if (fork() == 0) {
            close(server_socket); // Close the server socket in the child process
            handle_client(client_socket);
            close(client_socket);
            exit(EXIT_SUCCESS);
        }

        close(client_socket); // Close the client socket in the parent process
    }

    // Close the server socket (will never reach here)
    close(server_socket);
    return 0;
}

// Function to handle client communication
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("New client connected\n");

    // Communicate with the client
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_read <= 0) {
            printf("Client disconnected\n");
            break; // Client disconnected
        }

        printf("Client: %s", buffer);
        
        // Echo the message back to the client
        send(client_socket, buffer, bytes_read, 0);
    }
}

// Signal handler for cleaning up zombie processes
void sigchld_handler(int signo) {
    (void) signo; // Unused parameter

    // Reap all dead processes to avoid zombie processes
    while (waitpid(-1, NULL, WNOHANG) > 0);
}