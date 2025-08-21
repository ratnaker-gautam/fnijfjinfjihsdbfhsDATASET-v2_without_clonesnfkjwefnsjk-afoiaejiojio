//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_MSG_LEN 1024
#define MAX_CLIENTS 10

int main() {
    // Create a socket for the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(12345);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections on the server socket
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Initialize the array of client sockets
    int client_sockets[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1;
    }

    // Loop forever, accepting connections and handling messages from clients
    while (1) {
        // Accept a connection from a client
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept");
            continue;
        }

        // Add the client socket to the array of client sockets
        int index = -1;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            // No more available client slots
            close(client_socket);
            continue;
        }

        client_sockets[index] = client_socket;

        // Fork a new process to handle the client
        if (fork() == 0) {
            // Child process
            close(server_socket);

            // Receive messages from the client
            char message[MAX_MSG_LEN];
            while (1) {
                int num_bytes = recv(client_socket, message, MAX_MSG_LEN, 0);
                if (num_bytes <= 0) {
                    // Client disconnected
                    break;
                }

                // Broadcast the message to all other clients
                for (int i = 0; i < MAX_CLIENTS; i++) {
                    if (i == index || client_sockets[i] == -1) {
                        continue;
                    }

                    send(client_sockets[i], message, num_bytes, 0);
                }
            }

            // Close the client socket
            close(client_socket);

            // Exit the child process
            exit(EXIT_SUCCESS);
        }

        // Parent process
        close(client_socket);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}