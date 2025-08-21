//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received;

    // Indulging in a welcoming message to the client.
    const char *welcome_msg = "Welcome to the Chat Server! Type 'exit' to leave.\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    while (1) {
        // Receiving a message from the client.
        memset(buffer, 0, BUFFER_SIZE); // Clearing the buffer
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_received <= 0) {
            fprintf(stderr, "Client disconnected or error occurred.\n");
            break;
        }

        // Reflecting on what was heard.
        printf("Received: %s", buffer);
        if (strncmp(buffer, "exit", 4) == 0) {
            printf("Client has decided to exit, goodbye!\n");
            break;
        }

        // Echoing the message back to the client.
        send(client_socket, buffer, bytes_received, 0);
    }

    // An introspective farewell as we close the socket.
    close(client_socket);
    printf("Client socket closed.\n");
}

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Embracing the concept of socket creation.
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Committing to the reuse of the address.
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Preparing the address structure to listen on.
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the address and port.
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Anticipating incoming connections.
    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accepting a new client connection.
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accepting client failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected.\n");
        
        // Spending quality time with the client in a separate thread.
        if (fork() == 0) {
            // Child process handles the client
            close(server_fd); // Close the server socket in child
            handle_client(client_socket);
            exit(0);
        }
        
        // Parent process also needs the client socket closed
        close(client_socket);
    }

    // Any thoughts of cleanup? Nah, we’re just exiting. 
    return 0;
}