//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

// Constants
#define PORT 8080
#define MAX_CLIENTS 100
#define MAX_MESSAGE_LENGTH 1024

// Global variables
int server_socket;
int client_sockets[MAX_CLIENTS];
int num_clients;

// Function prototypes
void *handle_client(void *arg);

int main() {
    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    // Bind the server socket to the port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        return 1;
    }

    // Initialize the client sockets array
    for (int i = 0; i < MAX_CLIENTS; i++) {
        client_sockets[i] = -1;
    }

    // Main loop: accept incoming connections and create threads to handle them
    while (1) {
        // Accept an incoming connection
        struct sockaddr_in client_address;
        socklen_t client_address_length = sizeof(client_address);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Find an empty slot in the client sockets array
        int empty_slot = -1;
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == -1) {
                empty_slot = i;
                break;
            }
        }

        // If there are no empty slots, print an error message and close the connection
        if (empty_slot == -1) {
            printf("Server is full. Connection refused.\n");
            close(client_socket);
            continue;
        }

        // Add the client socket to the array
        client_sockets[empty_slot] = client_socket;
        num_clients++;

        // Create a thread to handle the client
        pthread_t thread;
        if (pthread_create(&thread, NULL, handle_client, (void *)empty_slot) != 0) {
            perror("pthread_create");
            close(client_socket);
            continue;
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}

void *handle_client(void *arg) {
    // Get the client socket index
    int client_socket_index = (int)arg;

    // Get the client socket
    int client_socket = client_sockets[client_socket_index];

    // Send a welcome message to the client
    const char *welcome_message = "Welcome to the chat server!\n";
    if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
        perror("send");
        close(client_socket);
        return NULL;
    }

    // Main loop: receive messages from the client and broadcast them to all other clients
    while (1) {
        // Receive a message from the client
        char message[MAX_MESSAGE_LENGTH];
        int message_length = recv(client_socket, message, MAX_MESSAGE_LENGTH, 0);
        if (message_length == -1) {
            perror("recv");
            close(client_socket);
            return NULL;
        } else if (message_length == 0) {
            // Client has closed the connection
            printf("Client has disconnected.\n");
            close(client_socket);
            client_sockets[client_socket_index] = -1;
            num_clients--;
            return NULL;
        }

        // Broadcast the message to all other clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] != -1 && i != client_socket_index) {
                if (send(client_sockets[i], message, message_length, 0) == -1) {
                    perror("send");
                    close(client_sockets[i]);
                    client_sockets[i] = -1;
                    num_clients--;
                }
            }
        }
    }

    return NULL;
}