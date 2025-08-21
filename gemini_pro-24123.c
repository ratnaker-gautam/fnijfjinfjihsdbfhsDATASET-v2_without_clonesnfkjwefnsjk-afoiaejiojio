//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

// Constants for the server and client
#define SERVER_PORT 5555
#define SERVER_IP "127.0.0.1"
#define BUFFER_SIZE 1024

int main() {
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding server socket");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, 5) < 0) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }

    // Accept a connection from a client
    struct sockaddr_in client_address;
    int client_socket;
    int client_address_len = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
    if (client_socket < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client
    char buffer[BUFFER_SIZE];
    int received_bytes;
    received_bytes = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (received_bytes < 0) {
        perror("Error receiving data");
        exit(EXIT_FAILURE);
    }

    // Print the data received from the client
    printf("Received data: %s", buffer);

    // Send data to the client
    char *message = "Hello from the server!";
    int sent_bytes;
    sent_bytes = send(client_socket, message, strlen(message), 0);
    if (sent_bytes < 0) {
        perror("Error sending data");
        exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(client_socket);

    // Close the server socket
    close(server_socket);

    return 0;
}