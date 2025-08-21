//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Create a decentralized chat application using C Socket programming.
// Each client can connect to any other client and send messages.
// The server will not be involved in the communication between clients.

// Define the port number for the chat application.
#define PORT 8080

// Define the maximum number of clients that can connect to the server.
#define MAX_CLIENTS 10

// Define the maximum size of a message that can be sent.
#define MAX_MESSAGE_SIZE 1024

// Create a structure to store the information about each client.
typedef struct client {
    int socket_fd;
    char *username;
} client;

// Create an array to store the information about the clients.
client clients[MAX_CLIENTS];

// Create a function to add a new client to the array.
void add_client(int socket_fd, char *username) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket_fd == 0) {
            clients[i].socket_fd = socket_fd;
            clients[i].username = username;
            break;
        }
    }
}

// Create a function to remove a client from the array.
void remove_client(int socket_fd) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket_fd == socket_fd) {
            clients[i].socket_fd = 0;
            clients[i].username = NULL;
            break;
        }
    }
}

// Create a function to send a message to a client.
void send_message(int socket_fd, char *message) {
    send(socket_fd, message, strlen(message), 0);
}

// Create a function to receive a message from a client.
void receive_message(int socket_fd, char *message) {
    recv(socket_fd, message, MAX_MESSAGE_SIZE, 0);
}

// Create a function to handle a client connection.
void handle_client(int socket_fd) {
    char message[MAX_MESSAGE_SIZE];

    // Receive the username from the client.
    receive_message(socket_fd, message);

    // Add the client to the array.
    add_client(socket_fd, message);

    // Send a welcome message to the client.
    send_message(socket_fd, "Welcome to the chat application!");

    // Loop until the client disconnects.
    while (1) {
        // Receive a message from the client.
        receive_message(socket_fd, message);

        // If the client has disconnected, break out of the loop.
        if (strcmp(message, "exit") == 0) {
            break;
        }

        // Send the message to all other clients.
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket_fd != socket_fd && clients[i].socket_fd != 0) {
                send_message(clients[i].socket_fd, message);
            }
        }
    }

    // Remove the client from the array.
    remove_client(socket_fd);
}

// Create a function to start the chat application.
void start_chat_application() {
    // Create a socket for the chat application.
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // Set the socket options.
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Bind the socket to the port.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections.
    listen(server_fd, MAX_CLIENTS);

    // Accept incoming connections.
    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);

        // Handle the client connection.
        handle_client(client_fd);
    }

    // Close the socket.
    close(server_fd);
}

// The main function.
int main() {
    // Start the chat application.
    start_chat_application();

    return 0;
}