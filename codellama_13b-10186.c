//Code Llama-13B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 100
#define MAX_MESSAGE_LENGTH 1024

int main(int argc, char *argv[]) {
    // Initialize socket
    int server_socket;
    struct sockaddr_in server_address;
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
    if (client_socket < 0) {
        perror("Error accepting incoming connection");
        exit(1);
    }

    // Receive data from client
    char message[MAX_MESSAGE_LENGTH];
    if (recv(client_socket, message, MAX_MESSAGE_LENGTH, 0) < 0) {
        perror("Error receiving data from client");
        exit(1);
    }

    // Print received data
    printf("Received message: %s\n", message);

    // Send data to client
    if (send(client_socket, message, strlen(message), 0) < 0) {
        perror("Error sending data to client");
        exit(1);
    }

    // Close socket
    close(client_socket);

    return 0;
}