//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: sophisticated
// Server side C program to demonstrate Socket programming
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

// Define the maximum number of clients the server can handle
#define MAX_CLIENTS 5

// Main function
int main() {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating the socket");
        return -1;
    }

    // Define the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // Bind the socket to the server address
    int bind_status = bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address));
    if (bind_status == -1) {
        perror("Error binding the socket");
        return -1;
    }

    // Listen for incoming connections
    int listen_status = listen(server_socket, MAX_CLIENTS);
    if (listen_status == -1) {
        perror("Error listening for connections");
        return -1;
    }

    // Declare an array of client sockets
    int client_sockets[MAX_CLIENTS];

    // Loop to handle multiple clients
    while(1) {
        // Accept incoming connections
        int client_socket_index = -1;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                client_socket_index = i;
                break;
            }
        }
        if (client_socket_index == -1) {
            perror("Error finding an available client socket");
            return -1;
        }

        struct sockaddr_in client_address;
        socklen_t client_address_size = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_size);
        if (client_socket == -1) {
            perror("Error accepting the connection");
            continue;
        }

        // Add the client socket to the array
        client_sockets[client_socket_index] = client_socket;

        // Receive data from the client
        char buffer[256];
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received == -1) {
            perror("Error receiving data from the client");
            continue;
        }

        // Process the received data
        printf("Received from client: %s\n", buffer);

        // Send data back to the client
        int bytes_sent = send(client_socket, "Hello from the server!", strlen("Hello from the server!") + 1, 0);
        if (bytes_sent == -1) {
            perror("Error sending data to the client");
            continue;
        }

        // Close the client socket
        close(client_socket);

        // Remove the client socket from the array
        client_sockets[client_socket_index] = -1;
    }

    // Close the server socket
    close(server_socket);

    return 0;
}