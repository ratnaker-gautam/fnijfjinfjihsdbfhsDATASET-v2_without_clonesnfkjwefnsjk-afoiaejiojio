//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// Function to receive data from client
void receive_data(int socket_fd, char *buffer, int buffer_size) {
    memset(buffer, 0, buffer_size); // Clear buffer
    int bytes_received = recv(socket_fd, buffer, buffer_size, 0); // Receive data from client
    if (bytes_received < 0) {
        perror("Error receiving data");
        exit(1);
    }
    // Print received data
    printf("Received data: %s\n", buffer);
}

// Function to send data to client
void send_data(int socket_fd, char *data, int data_size) {
    int bytes_sent = send(socket_fd, data, data_size, 0); // Send data to client
    if (bytes_sent < 0) {
        perror("Error sending data");
        exit(1);
    }
    // Print sent data
    printf("Sent data: %s\n", data);
}

int main() {
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Create a socket address struct
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr)); // Clear the address
    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_port = htons(8080); // Port number
    server_addr.sin_addr.s_addr = INADDR_ANY; // Any IP address

    // Bind the socket to the address
    int bind_result = bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (bind_result < 0) {
        perror("Error binding to address");
        exit(1);
    }

    // Listen for incoming connections
    int listen_result = listen(socket_fd, 5); // Accept up to 5 connections
    if (listen_result < 0) {
        perror("Error listening");
        exit(1);
    }

    // Accept incoming connection
    int client_fd = accept(socket_fd, NULL, NULL);
    if (client_fd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data from client
    char buffer[256];
    receive_data(client_fd, buffer, sizeof(buffer));

    // Send data to client
    send_data(client_fd, "Hello, client!", 16);

    // Close the socket
    close(client_fd);

    return 0;
}