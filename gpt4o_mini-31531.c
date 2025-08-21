//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int n;

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        n = read(client_socket, buffer, sizeof(buffer));
        if (n <= 0) {
            printf("Client disconnected.\n");
            break;
        }
        printf("Client: %s", buffer);
        
        char reply[BUFFER_SIZE];
        printf("Server: ");
        bzero(reply, BUFFER_SIZE);
        fgets(reply, sizeof(reply), stdin);

        write(client_socket, reply, strlen(reply) + 1);
    }
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully.\n");

    // Clear server address struct
    bzero(&server_addr, sizeof(server_addr));

    // Initialize server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Binding success on port %d\n", PORT);

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Error listening");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Listening for connections...\n");

    client_len = sizeof(client_addr);

    // Accept clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket < 0) {
            perror("Error accepting client");
            continue; // Skip to next iteration in case of error
        }
        printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));

        // Fork to handle multiple clients
        if (fork() == 0) {
            close(server_socket); // Child process should close the listening socket
            handle_client(client_socket);
            exit(0); // End child process after handling
        }
        close(client_socket); // Parent process closes the connected socket
    }

    // Close server socket if the loop is somehow exited
    close(server_socket);
    return 0;
}