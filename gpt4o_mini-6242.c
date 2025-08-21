//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 5

// Function to get the current time as a string
char *get_current_time() {
    time_t now;
    time(&now);
    char *time_string = ctime(&now);
    time_string[strlen(time_string) - 1] = '\0'; // Remove newline
    return time_string;
}

// Function to create and set up the socket
int setup_server_socket() {
    int server_fd;
    struct sockaddr_in address;

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    return server_fd;
}

// Function to handle client connection
void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send welcome message to client
    const char *welcome_message = "Welcome to the Artistic Echo Server!\n";
    send(client_fd, welcome_message, strlen(welcome_message), 0);

    // Receive messages and send back echoed messages with current time
    while ((bytes_read = recv(client_fd, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the received string

        // Echo the message back to the client with the current time
        char response[BUFFER_SIZE + 100];
        snprintf(response, sizeof(response), "[%s] You said: %s", get_current_time(), buffer);
        send(client_fd, response, strlen(response), 0);
    }

    // Close the client socket
    close(client_fd);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    socklen_t addr_len = sizeof(address);

    server_fd = setup_server_socket();
    printf("Artistic Echo Server is running on port %d...\n", PORT);

    // Main loop to accept and handle clients
    while (1) {
        printf("Waiting for a connection...\n");
        client_fd = accept(server_fd, (struct sockaddr *)&address, &addr_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }
        printf("Connected to client!\n");
        
        // Handle the client connection in a separate function
        handle_client(client_fd);
        printf("Client disconnected.\n");
    }

    // Cleanup and close the server socket
    close(server_fd);
    return 0;
}