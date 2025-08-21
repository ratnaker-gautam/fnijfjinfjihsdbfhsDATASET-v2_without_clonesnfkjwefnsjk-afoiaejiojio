//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10
#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Create a socket for the server to listen on.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create server socket");
        exit(1);
    }

    // Set up the server address and port.
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address.
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Could not bind server socket");
        exit(1);
    }

    // Start listening for incoming connections.
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Could not listen on server socket");
        exit(1);
    }

    // Initialize the list of client sockets.
    int client_sockets[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1;
    }

    // Main server loop.
    while (1) {
        // Accept incoming connections.
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket == -1) {
            perror("Could not accept client connection");
            continue;
        }

        // Find an empty slot in the list of client sockets.
        int client_index = -1;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                client_index = i;
                break;
            }
        }

        // If there are no empty slots, close the connection.
        if (client_index == -1) {
            close(client_socket);
            continue;
        }

        // Add the client socket to the list.
        client_sockets[client_index] = client_socket;

        // Send a welcome message to the client.
        char welcome_message[] = "Welcome to the server!\n";
        if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
            perror("Could not send welcome message to client");
            close(client_sockets[client_index]);
            client_sockets[client_index] = -1;
            continue;
        }

        // Receive a message from the client.
        char buffer[MAX_BUFFER_SIZE];
        int bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);
        if (bytes_received == -1) {
            perror("Could not receive message from client");
            close(client_sockets[client_index]);
            client_sockets[client_index] = -1;
            continue;
        }

        // Echo the message back to the client.
        if (send(client_socket, buffer, bytes_received, 0) == -1) {
            perror("Could not send message to client");
            close(client_sockets[client_index]);
            client_sockets[client_index] = -1;
            continue;
        }

        // Close the connection.
        close(client_sockets[client_index]);
        client_sockets[client_index] = -1;
    }

    // Close the server socket.
    close(server_socket);

    return 0;
}