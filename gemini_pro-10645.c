//GEMINI-pro DATASET v1.0 Category: Networking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the port number that the server will listen on
#define PORT 8080

// Create a socket file descriptor
int create_socket() {
    int socket_fd;

    // Create a socket using the socket() system call
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    return socket_fd;
}

// Bind the socket to a specific IP address and port
void bind_socket(int socket_fd) {
    struct sockaddr_in server_addr;

    // Set the server's IP address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server's IP address and port
    if (bind(socket_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
}

// Listen for incoming connections on the socket
void listen_socket(int socket_fd) {
    // Listen for incoming connections on the socket
    if (listen(socket_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
}

// Accept an incoming connection on the socket
int accept_connection(int socket_fd) {
    int client_socket_fd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Accept an incoming connection on the socket
    client_socket_fd = accept(socket_fd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_socket_fd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    return client_socket_fd;
}

// Send a message to a client
void send_message(int client_socket_fd, char *message) {
    // Send a message to the client
    if (send(client_socket_fd, message, strlen(message), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }
}

// Receive a message from a client
void receive_message(int client_socket_fd, char *buffer, int buffer_size) {
    // Receive a message from the client
    if (recv(client_socket_fd, buffer, buffer_size, 0) == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
}

// Close a socket
void close_socket(int socket_fd) {
    // Close the socket
    if (close(socket_fd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main(int argc, char **argv) {
    int socket_fd, client_socket_fd;
    char buffer[1024];

    // Create a socket
    socket_fd = create_socket();

    // Bind the socket to a specific IP address and port
    bind_socket(socket_fd);

    // Listen for incoming connections on the socket
    listen_socket(socket_fd);

    // Accept an incoming connection on the socket
    client_socket_fd = accept_connection(socket_fd);

    // Receive a message from the client
    receive_message(client_socket_fd, buffer, sizeof(buffer));

    // Print the message received from the client
    printf("Message received from client: %s\n", buffer);

    // Send a message to the client
    send_message(client_socket_fd, "Hello from server!\n");

    // Close the client socket
    close_socket(client_socket_fd);

    // Close the server socket
    close_socket(socket_fd);

    return 0;
}