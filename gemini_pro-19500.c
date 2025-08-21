//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

// The server socket
int server_socket;

// An array of client sockets
int client_sockets[MAX_CLIENTS];

// A buffer for incoming messages
char message_buffer[MAX_MSG_SIZE];

// Function to handle client connections
void handle_client(int client_socket) {
    // Receive the message from the client
    recv(client_socket, message_buffer, MAX_MSG_SIZE, 0);

    // Print the message to the console
    printf("Client says: %s\n", message_buffer);

    // Send a response to the client
    send(client_socket, "Hello from the server!\n", strlen("Hello from the server!\n"), 0);

    // Close the client socket
    close(client_socket);
}

// Function to start the server
void start_server() {
    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Set the server socket to be reusable
    int reuse_addr = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr));

    // Bind the server socket to the port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);
    server_address.sin_addr.s_addr = INADDR_ANY;
    bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address));

    // Listen for incoming connections
    listen(server_socket, MAX_CLIENTS);

    // Accept incoming connections
    while (1) {
        // Accept the next incoming connection
        int client_socket = accept(server_socket, NULL, NULL);

        // Add the client socket to the array of client sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = client_socket;
                break;
            }
        }

        // Handle the client connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *) &handle_client, (void *) client_socket);
    }

    // Close the server socket
    close(server_socket);
}

// Main function
int main() {
    // Start the server
    start_server();

    return 0;
}