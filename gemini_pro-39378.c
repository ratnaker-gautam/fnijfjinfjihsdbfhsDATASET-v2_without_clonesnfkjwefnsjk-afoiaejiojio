//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the port number that the server will listen on
#define PORT 8080

// Create a socket descriptor
int server_socket;

// Create an array of client sockets
int client_sockets[MAX_CLIENTS];

// Create a buffer to store the incoming data
char buffer[1024];

// Initialize the server
void init_server() {
    // Create a socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(1);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("setsockopt");
        exit(1);
    }

    // Bind the socket to the port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);
}

// Accept incoming connections
void accept_connections() {
    // Loop until a connection is accepted
    while (1) {
        // Accept a connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Add the client socket to the array of client sockets
        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                client_sockets[i] = client_socket;
                break;
            }
        }

        // If the array of client sockets is full, close the connection
        if (i == MAX_CLIENTS) {
            close(client_socket);
            continue;
        }

        // Send a welcome message to the client
        char welcome_message[] = "Welcome to the chat server!\n";
        if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
            perror("send");
            close(client_socket);
            continue;
        }
    }
}

// Receive data from clients
void receive_data() {
    // Loop until there is data to receive
    while (1) {
        // Check each client socket for data
        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] != -1) {
                // Receive data from the client
                int num_bytes = recv(client_sockets[i], buffer, sizeof(buffer), 0);
                if (num_bytes == -1) {
                    perror("recv");
                    close(client_sockets[i]);
                    client_sockets[i] = -1;
                    continue;
                }

                // If the client has disconnected, close the connection
                if (num_bytes == 0) {
                    close(client_sockets[i]);
                    client_sockets[i] = -1;
                    continue;
                }

                // Send the data to all other clients
                int j;
                for (j = 0; j < MAX_CLIENTS; j++) {
                    if (client_sockets[j] != -1 && i != j) {
                        if (send(client_sockets[j], buffer, num_bytes, 0) == -1) {
                            perror("send");
                            close(client_sockets[j]);
                            client_sockets[j] = -1;
                        }
                    }
                }
            }
        }
    }
}

// Main function
int main() {
    // Initialize the server
    init_server();

    // Accept incoming connections
    accept_connections();

    // Receive data from clients
    receive_data();

    // Close the server socket
    close(server_socket);

    return 0;
}