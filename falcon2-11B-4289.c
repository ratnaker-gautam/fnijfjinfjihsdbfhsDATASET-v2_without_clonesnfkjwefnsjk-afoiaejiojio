//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: rigorous
// Browser Plugin Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Function to create a TCP socket
int create_socket() {
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error creating socket");
        exit(1);
    }
    return socket_fd;
}

// Function to bind the socket to an address and port
void bind_socket(int socket_fd, const char* address, int port) {
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = inet_addr(address);

    int bind_result = bind(socket_fd, (struct sockaddr*)&server_address, sizeof(server_address));
    if (bind_result == -1) {
        perror("Error binding socket");
        exit(1);
    }
}

// Function to listen for incoming connections
void listen_for_connections(int socket_fd, int backlog) {
    int listen_result = listen(socket_fd, backlog);
    if (listen_result == -1) {
        perror("Error listening on socket");
        exit(1);
    }
}

// Function to accept incoming connections
int accept_connection(int socket_fd) {
    int client_socket_fd;
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);

    client_socket_fd = accept(socket_fd, (struct sockaddr*)&client_address, &client_len);
    if (client_socket_fd == -1) {
        perror("Error accepting connection");
        exit(1);
    }

    return client_socket_fd;
}

// Function to handle incoming data from clients
void handle_incoming_data(int socket_fd, char* buffer, int buffer_size) {
    int bytes_received;

    bytes_received = recv(socket_fd, buffer, buffer_size, 0);
    if (bytes_received == -1) {
        perror("Error receiving data");
        exit(1);
    }

    // Process the received data
    printf("Received data: %s\n", buffer);

    // Send a response back to the client
    char response[256];
    snprintf(response, sizeof(response), "Thank you for connecting!");
    send(socket_fd, response, strlen(response), 0);
}

// Function to close the socket
void close_socket(int socket_fd) {
    close(socket_fd);
}

// Main function
int main() {
    int socket_fd = create_socket();
    if (socket_fd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    bind_socket(socket_fd, "localhost", 8080);
    listen_for_connections(socket_fd, 5);

    int client_socket_fd = accept_connection(socket_fd);
    if (client_socket_fd == -1) {
        perror("Error accepting connection");
        exit(1);
    }

    char buffer[256];
    int buffer_size = sizeof(buffer);

    while (1) {
        handle_incoming_data(client_socket_fd, buffer, buffer_size);
    }

    close_socket(client_socket_fd);
    close_socket(socket_fd);

    return 0;
}