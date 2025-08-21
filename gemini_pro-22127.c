//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the maximum number of clients that can be connected to the server
#define MAX_CLIENTS 10

// Define the maximum size of a message that can be sent or received
#define MAX_MESSAGE_SIZE 1024

// Create a structure to represent a client
typedef struct client {
    int socket_fd;
    char username[32];
} client_t;

// Create an array of clients to store the connected clients
client_t clients[MAX_CLIENTS];

// Create a server socket
int server_socket;

// Create a function to handle client connections
void handle_client(int client_socket) {
    // Receive the client's username
    char username[32];
    recv(client_socket, username, sizeof(username), 0);

    // Add the client to the list of connected clients
    int i;
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket_fd == 0) {
            clients[i].socket_fd = client_socket;
            strcpy(clients[i].username, username);
            break;
        }
    }

    // Send a welcome message to the client
    char welcome_message[1024];
    sprintf(welcome_message, "Welcome to the chat server, %s!", username);
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    // Loop until the client disconnects
    while (1) {
        // Receive a message from the client
        char message[MAX_MESSAGE_SIZE];
        int message_length = recv(client_socket, message, sizeof(message), 0);

        // If the client has disconnected, break out of the loop
        if (message_length == 0) {
            break;
        }

        // Send the message to all of the other connected clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket_fd != client_socket && clients[i].socket_fd != 0) {
                send(clients[i].socket_fd, message, message_length, 0);
            }
        }
    }

    // Remove the client from the list of connected clients
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket_fd == client_socket) {
            clients[i].socket_fd = 0;
            break;
        }
    }

    // Close the client's socket
    close(client_socket);
}

int main() {
    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    // Set the server socket to be reusable
    int reuse_addr = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr)) == -1) {
        perror("setsockopt");
        return 1;
    }

    // Bind the server socket to the IP address and port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(5000);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) == -1) {
        perror("listen");
        return 1;
    }

    // Accept incoming connections and handle them in a separate thread
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        pthread_t thread;
        pthread_create(&thread, NULL, (void *)handle_client, (void *)client_socket);
        pthread_detach(thread);
    }

    // Close the server socket
    close(server_socket);

    return 0;
}