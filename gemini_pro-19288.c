//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define constants
#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

// Define a client structure
typedef struct client {
    int socket;
    struct sockaddr_in addr;
    char buffer[BUFFER_SIZE];
    int buffer_len;
} client_t;

// Initialize a client
void init_client(client_t *client) {
    memset(client, 0, sizeof(client_t));
    client->socket = -1;
    client->buffer_len = 0;
}

// Create a socket
int create_socket() {
    int socket_fd;

    // Create a socket
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    return socket_fd;
}

// Bind a socket to a port
int bind_socket(int socket_fd, int port) {
    struct sockaddr_in addr;

    // Define the address
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the socket
    if (bind(socket_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return -1;
    }

    return 0;
}

// Listen for incoming connections
int listen_socket(int socket_fd) {
    // Listen for incoming connections
    if (listen(socket_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        return -1;
    }

    return 0;
}

// Accept an incoming connection
int accept_connection(int socket_fd, client_t *client) {
    int client_socket;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;

    // Accept an incoming connection
    if ((client_socket = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
        perror("accept");
        return -1;
    }

    // Initialize the client
    init_client(client);
    client->socket = client_socket;
    client->addr = client_addr;

    return 0;
}

// Send a message to a client
int send_message(client_t *client, char *message) {
    // Send the message
    if (send(client->socket, message, strlen(message), 0) < 0) {
        perror("send");
        return -1;
    }

    return 0;
}

// Receive a message from a client
int receive_message(client_t *client) {
    int bytes_received;

    // Receive the message
    if ((bytes_received = recv(client->socket, client->buffer, BUFFER_SIZE, 0)) < 0) {
        perror("recv");
        return -1;
    }

    // Update the buffer length
    client->buffer_len = bytes_received;

    return 0;
}

// Close a client's connection
int close_client(client_t *client) {
    // Close the client's socket
    if (client->socket != -1) {
        close(client->socket);
    }

    return 0;
}

// Main function
int main() {
    int server_socket;
    client_t clients[MAX_CLIENTS];
    int num_clients;
    fd_set read_fds;

    // Create a socket
    if ((server_socket = create_socket()) < 0) {
        return -1;
    }

    // Bind the socket
    if (bind_socket(server_socket, PORT) < 0) {
        return -1;
    }

    // Listen for incoming connections
    if (listen_socket(server_socket) < 0) {
        return -1;
    }

    // Initialize the clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
        init_client(&clients[i]);
    }

    // Main loop
    while (1) {
        // Clear the read file descriptor set
        FD_ZERO(&read_fds);

        // Add the server socket to the read file descriptor set
        FD_SET(server_socket, &read_fds);

        // Add the client sockets to the read file descriptor set
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket != -1) {
                FD_SET(clients[i].socket, &read_fds);
            }
        }

        // Select on the read file descriptor set
        if (select(FD_SETSIZE, &read_fds, NULL, NULL, NULL) < 0) {
            perror("select");
            return -1;
        }

        // Check if there is an incoming connection
        if (FD_ISSET(server_socket, &read_fds)) {
            // Accept the connection
            if (accept_connection(server_socket, &clients[num_clients]) < 0) {
                return -1;
            }

            // Increment the number of clients
            num_clients++;
        }

        // Check if there is a message from a client
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket != -1 && FD_ISSET(clients[i].socket, &read_fds)) {
                // Receive the message
                if (receive_message(&clients[i]) < 0) {
                    return -1;
                }

                // Send a message back to the client
                if (send_message(&clients[i], "Hello, world!") < 0) {
                    return -1;
                }
            }
        }
    }

    // Close the server socket
    close(server_socket);

    // Close the clients' connections
    for (int i = 0; i < MAX_CLIENTS; i++) {
        close_client(&clients[i]);
    }

    return 0;
}