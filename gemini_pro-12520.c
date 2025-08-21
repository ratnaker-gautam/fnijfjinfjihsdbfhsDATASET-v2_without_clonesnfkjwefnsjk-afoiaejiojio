//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum length of a message
#define MAX_MSG_LEN 1024

// Create a socket for the server
int create_server_socket() {
    int server_socket;

    // Create a socket for the server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create server socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("Could not set socket options");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("Could not bind socket to port");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, SOMAXCONN) == -1) {
        perror("Could not listen for incoming connections");
        exit(EXIT_FAILURE);
    }

    return server_socket;
}

// Accept a connection from a client
int accept_client_connection(int server_socket) {
    int client_socket;

    // Accept a connection from a client
    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
        perror("Could not accept client connection");
        exit(EXIT_FAILURE);
    }

    return client_socket;
}

// Handle a client connection
void handle_client_connection(int client_socket) {
    char msg_buf[MAX_MSG_LEN];
    int msg_len;

    // Receive a message from the client
    msg_len = recv(client_socket, msg_buf, MAX_MSG_LEN, 0);
    if (msg_len == -1) {
        perror("Could not receive message from client");
        exit(EXIT_FAILURE);
    }

    // Print the message from the client
    printf("Received message from client: %s\n", msg_buf);

    // Send a message back to the client
    msg_len = send(client_socket, "Hello from the server!", 22, 0);
    if (msg_len == -1) {
        perror("Could not send message to client");
        exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;

    // Create a server socket
    server_socket = create_server_socket();

    // Main loop: accept client connections and handle them
    while (1) {
        // Accept a connection from a client
        client_socket = accept_client_connection(server_socket);

        // Handle the client connection
        handle_client_connection(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}