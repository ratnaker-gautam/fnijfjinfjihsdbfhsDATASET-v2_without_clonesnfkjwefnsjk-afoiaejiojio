//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 8080

// Create a socket for the server
int create_server_socket() {
    int server_socket;
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    return server_socket;
}

// Bind the server socket to the port number
void bind_server_socket(int server_socket) {
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
}

// Listen for incoming connections on the server socket
void listen_for_connections(int server_socket) {
    if (listen(server_socket, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
}

// Accept an incoming connection on the server socket
int accept_connection(int server_socket) {
    int client_socket;
    if ((client_socket = accept(server_socket, NULL, NULL)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_socket;
}

// Send a message to the client
void send_message(int client_socket, char *message) {
    if (send(client_socket, message, strlen(message), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
}

// Receive a message from the client
void receive_message(int client_socket, char *buffer) {
    if (recv(client_socket, buffer, 1024, 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
}

// Close the socket
void close_socket(int socket) {
    if (close(socket) < 0) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    // Create a server socket
    int server_socket = create_server_socket();

    // Bind the server socket to the port number
    bind_server_socket(server_socket);

    // Listen for incoming connections on the server socket
    listen_for_connections(server_socket);

    // Accept an incoming connection on the server socket
    int client_socket = accept_connection(server_socket);

    // Send a message to the client
    char *message = "Hello, world!";
    send_message(client_socket, message);

    // Receive a message from the client
    char buffer[1024];
    receive_message(client_socket, buffer);

    // Print the message from the client
    printf("Message from client: %s\n", buffer);

    // Close the sockets
    close_socket(client_socket);
    close_socket(server_socket);

    return 0;
}