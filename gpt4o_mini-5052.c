//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // For close()
#include <arpa/inet.h> // For inet_addr
#include <errno.h> // For error handling

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void chat_with_client(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    int valread;

    while (1) {
        valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread < 0) {
            handle_error("Failed to read from the socket");
        }
        
        if (strcmp(buffer, "exit\n") == 0) {
            printf("Client requested to exit. Closing connection...\n");
            break;
        }

        printf("Message from client: %s", buffer);
        send(new_socket, buffer, valread, 0);
        memset(buffer, 0, BUFFER_SIZE); // Clear the buffer
    }

    close(new_socket);
    printf("Connection closed.\n");
}

int create_server_socket() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        handle_error("Socket creation failed");
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        handle_error("Set socket options error");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Bind to all interfaces
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        handle_error("Binding failed");
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        handle_error("Listen failed");
    }

    return server_fd;
}

int main() {
    int server_fd = create_server_socket();
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    int new_socket;

    printf("Server is running, waiting for connections...\n");

    while (1) {
        // Accept a connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            handle_error("Accept failed");
        }

        printf("New connection established!\n");

        chat_with_client(new_socket);
    }

    close(server_fd);
    return 0;
}