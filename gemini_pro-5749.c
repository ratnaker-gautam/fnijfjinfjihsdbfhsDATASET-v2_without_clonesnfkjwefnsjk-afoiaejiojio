//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Claude Shannon
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>  // for sockaddr_in and inet_addr
#include <sys/socket.h> // for socket functions
#include <signal.h>     // for SIGPIPE

#define BUFFER_SIZE 1024

// The server function
void server(int port_number) {
    int server_socket, client_socket;  // Server and client sockets
    struct sockaddr_in server_address, client_address;  // Server and client addresses
    socklen_t client_address_length = sizeof(client_address);
    int received_bytes, sent_bytes;  // Number of bytes received and sent

    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_address, 0, sizeof(server_address));  // Zero out the server address
    server_address.sin_family = AF_INET;  // Set the address family to IPv4
    server_address.sin_addr.s_addr = INADDR_ANY;  // Set the IP address to listen on all interfaces
    server_address.sin_port = htons(port_number);  // Set the port number

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error binding server socket to address");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    while (1) { // Loop forever, waiting for connections
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
        if (client_socket == -1) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Send a message to the client
        const char *message = "Hello, client!\n";
        sent_bytes = send(client_socket, message, strlen(message), 0);
        if (sent_bytes == -1) {
            perror("Error sending message to client");
            close(client_socket);
            continue;
        }

        // Receive a message from the client
        char buffer[BUFFER_SIZE];
        received_bytes = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (received_bytes == -1) {
            perror("Error receiving message from client");
            close(client_socket);
            continue;
        }

        // Print the received message
        printf("Received message from client: %s\n", buffer);

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);
}

// The client function
void client(const char *ip_address, int port_number) {
    int client_socket;  // Client socket
    struct sockaddr_in server_address;  // Server address
    int sent_bytes, received_bytes;  // Number of bytes sent and received

    // Create a client socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        perror("Error creating client socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_address, 0, sizeof(server_address));  // Zero out the server address
    server_address.sin_family = AF_INET;  // Set the address family to IPv4
    server_address.sin_addr.s_addr = inet_addr(ip_address);  // Set the IP address of the server
    server_address.sin_port = htons(port_number);  // Set the port number

    // Connect to the server
    if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a message to the server
    const char *message = "Hello, server!\n";
    sent_bytes = send(client_socket, message, strlen(message), 0);
    if (sent_bytes == -1) {
        perror("Error sending message to server");
        close(client_socket);
        exit(1);
    }

    // Receive a message from the server
    char buffer[BUFFER_SIZE];
    received_bytes = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (received_bytes == -1) {
        perror("Error receiving message from server");
        close(client_socket);
        exit(1);
    }

    // Print the received message
    printf("Received message from server: %s\n", buffer);

    // Close the client socket
    close(client_socket);
}

int main() {
    // Ignore SIGPIPE signals (which can occur when writing to a closed socket)
    signal(SIGPIPE, SIG_IGN);

    // Start the server on port 12345
    printf("Starting server on port 12345...\n");
    server(12345);

    // Connect to the server
    printf("Connecting to server at 127.0.0.1:12345...\n");
    client("127.0.0.1", 12345);

    return 0;
}