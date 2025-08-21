//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9000
#define MAX_CLIENTS 10

// Structure to store client information
typedef struct client {
    int socket;
    char name[256];
} client;

// Array to store all connected clients
client clients[MAX_CLIENTS];

// Function to handle client connections
void handle_client(int client_socket) {
    // Receive the client's name
    char name[256];
    recv(client_socket, name, sizeof(name), 0);

    // Add the client to the array of clients
    int i;
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i].socket == 0) {
            clients[i].socket = client_socket;
            strcpy(clients[i].name, name);
            break;
        }
    }

    // Send a welcome message to the client
    char welcome_message[256];
    sprintf(welcome_message, "Welcome to the chat server, %s!", name);
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    // Loop to handle client messages
    while (1) {
        // Receive a message from the client
        char message[256];
        recv(client_socket, message, sizeof(message), 0);

        // Check if the client has sent a quit message
        if (strcmp(message, "/quit") == 0) {
            // Send a goodbye message to the client
            char goodbye_message[256];
            sprintf(goodbye_message, "Goodbye, %s!", name);
            send(client_socket, goodbye_message, strlen(goodbye_message), 0);

            // Close the client's socket
            close(client_socket);

            // Remove the client from the array of clients
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].socket == client_socket) {
                    clients[i].socket = 0;
                    break;
                }
            }

            // Break out of the loop
            break;
        }

        // Send the message to all other connected clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket != client_socket && clients[i].socket != 0) {
                // Send the message to the client
                send(clients[i].socket, message, strlen(message), 0);
            }
        }
    }
}

int main() {
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        return 1;
    }

    // Set up the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("Error binding server socket");
        return 1;
    }

    // Listen for client connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Error listening for client connections");
        return 1;
    }

    // Loop to handle client connections
    while (1) {
        // Accept a client connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Error accepting client connection");
            continue;
        }

        // Create a new thread to handle the client connection
        pthread_t thread;
        if (pthread_create(&thread, NULL, (void *) handle_client, (void *) client_socket) != 0) {
            perror("Error creating thread");
            close(client_socket);
            continue;
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}