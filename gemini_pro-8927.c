//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[256];
    int bytes_received;

    // Receive data from the client
    bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("Error receiving data from client");
        return;
    }

    // Process the data received from the client
    printf("Received data from client: %s\n", buffer);

    // Send a response back to the client
    const char *response = "Hello, client!";
    bytes_received = send(client_socket, response, strlen(response), 0);
    if (bytes_received < 0) {
        perror("Error sending data to client");
        return;
    }

    // Close the client socket
    close(client_socket);
}

// Main function
int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    int addr_len;

    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        return -1;
    }

    // Set up the server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding server socket to address");
        return -1;
    }

    // Listen for client connections
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Error listening for client connections");
        return -1;
    }

    while (1) {
        // Accept a client connection
        addr_len = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *) &client_address, &addr_len);
        if (client_socket < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client connection in a separate thread
        #pragma omp parallel
        {
            #pragma omp single
            {
                handle_client(client_socket);
            }
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}