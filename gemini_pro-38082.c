//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9000
#define MAX_CLIENTS 10

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[1024];
    int n;

    // Receive data from the client
    n = read(client_socket, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Error reading from socket");
        return;
    }

    // Process the data received from the client
    printf("Received data from client: %s\n", buffer);

    // Send data back to the client
    n = write(client_socket, "Hello from server!", 18);
    if (n < 0) {
        perror("Error writing to socket");
        return;
    }

    // Close the client socket
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_len;

    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Set the server address
    memset((char *) &server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        return -1;
    }

    // Listen for client connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Error listening for clients");
        return -1;
    }

    while (1) {
        // Accept a client connection
        client_address_len = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_len);
        if (client_socket < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle the client connection in a separate thread
        pthread_t thread;
        if (pthread_create(&thread, NULL, (void *) handle_client, (void *) client_socket) < 0) {
            perror("Error creating thread");
            close(client_socket);
            continue;
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}