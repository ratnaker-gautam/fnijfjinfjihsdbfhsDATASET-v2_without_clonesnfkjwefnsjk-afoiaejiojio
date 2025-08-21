//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define MAX_CLIENTS 10

struct client {
    int socket;
    struct sockaddr_in address;
    char *username;
};

int main(int argc, char **argv) {
    // Create a socket for the server
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Failed to create socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("Failed to bind socket");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Failed to listen for connections");
        return EXIT_FAILURE;
    }

    // Create an array of clients
    struct client clients[MAX_CLIENTS];
    for (int i = 0; i < MAX_CLIENTS; i++) {
        clients[i].socket = -1;
    }

    // Main loop
    while (1) {
        // Accept incoming connections
        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(server_socket, &read_fds);
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket != -1) {
                FD_SET(clients[i].socket, &read_fds);
            }
        }

        int max_fd = server_socket;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket != -1 && clients[i].socket > max_fd) {
                max_fd = clients[i].socket;
            }
        }

        int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
        if (activity == -1) {
            perror("Failed to select");
            return EXIT_FAILURE;
        }

        // Handle new connections
        if (FD_ISSET(server_socket, &read_fds)) {
            int client_socket = accept(server_socket, (struct sockaddr *) NULL, NULL);
            if (client_socket == -1) {
                perror("Failed to accept connection");
                continue;
            }

            // Find an empty slot for the new client
            int empty_slot = -1;
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].socket == -1) {
                    empty_slot = i;
                    break;
                }
            }

            if (empty_slot == -1) {
                // Server is full, send a message to the client and close the connection
                const char *message = "Server is full\n";
                send(client_socket, message, strlen(message), 0);
                close(client_socket);
                continue;
            }

            // Add the new client to the array of clients
            clients[empty_slot].socket = client_socket;
            clients[empty_slot].username = NULL;

            // Send a welcome message to the client
            const char *welcome_message = "Welcome to the chat server!\n";
            send(client_socket, welcome_message, strlen(welcome_message), 0);
        }

        // Handle messages from clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket != -1 && FD_ISSET(clients[i].socket, &read_fds)) {
                char buffer[256];
                int bytes_received = recv(clients[i].socket, buffer, sizeof(buffer), 0);
                if (bytes_received == -1) {
                    perror("Failed to receive message");
                    close(clients[i].socket);
                    clients[i].socket = -1;
                    continue;
                }

                if (bytes_received == 0) {
                    // Client has disconnected
                    close(clients[i].socket);
                    clients[i].socket = -1;
                    continue;
                }

                // Handle the message
                if (clients[i].username == NULL) {
                    // Client is setting their username
                    clients[i].username = strdup(buffer);
                    const char *username_message = "Your username is: ";
                    send(clients[i].socket, username_message, strlen(username_message), 0);
                    send(clients[i].socket, clients[i].username, strlen(clients[i].username), 0);
                    send(clients[i].socket, "\n", 1, 0);
                } else {
                    // Client is sending a message
                    for (int j = 0; j < MAX_CLIENTS; j++) {
                        if (clients[j].socket != -1 && j != i) {
                            const char *message = clients[i].username;
                            send(clients[j].socket, message, strlen(message), 0);
                            send(clients[j].socket, ": ", 2, 0);
                            send(clients[j].socket, buffer, bytes_received, 0);
                            send(clients[j].socket, "\n", 1, 0);
                        }
                    }
                }
            }
        }
    }

    // Close the server socket
    close(server_socket);

    // Free the memory allocated for the clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].username != NULL) {
            free(clients[i].username);
        }
    }

    return EXIT_SUCCESS;
}