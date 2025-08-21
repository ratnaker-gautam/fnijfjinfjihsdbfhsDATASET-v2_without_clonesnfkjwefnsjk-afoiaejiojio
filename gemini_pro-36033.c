//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: standalone
#include <stdio.h>  // Standard input/output operations
#include <stdlib.h> // For exit()
#include <string.h> // For strlen()
#include <sys/socket.h> // For socket(), bind(), listen(), accept() and connect()
#include <arpa/inet.h> // For AF_INET, SOCK_STREAM, sockaddr_in and inet_addr()
#include <signal.h>  // For signal() and SIGINT

// Define the maximum number of clients
#define MAX_CLIENTS 10
// Define the port number
#define PORT 8080

// Global variables
int server_socket, client_sockets[MAX_CLIENTS];
int num_clients = 0;

// Function to handle signals
void signal_handler(int signum) {
    // Handle the signal here
    printf("Received signal: %d\n", signum);
}

// Function to send a message to all clients
void send_message_all(char *message) {
    int i;
    for (i = 0; i < num_clients; i++) {
        send(client_sockets[i], message, strlen(message), 0);
    }
}

// Function to receive a message from a client
void receive_message_client(int client_socket) {
    char message[1024];
    int message_length;

    // Receive the message from the client
    message_length = recv(client_socket, message, sizeof(message), 0);

    // Check if the client has disconnected
    if (message_length == 0) {
        printf("Client has disconnected.\n");
        close(client_socket);
        return;
    }

    // Send the message to all other clients
    message[message_length] = '\0';  // Null-terminate the message
    send_message_all(message);
}

// Function to run the chat server
void run_chat_server() {
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_length;
    int client_socket;

    // Register the signal handler for SIGINT
    signal(SIGINT, signal_handler);

    // Create a TCP server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set the server address
    bzero(&server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Error binding server socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Error listening on server socket");
        exit(1);
    }

    // Accept incoming connections and handle them in a loop
    while (1) {
        // Accept an incoming connection
        client_address_length = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
        if (client_socket == -1) {
            perror("Error accepting client connection");
            continue;
        }

        // Add the client to the list of clients
        client_sockets[num_clients] = client_socket;
        num_clients++;

        // Send a welcome message to the client
        char welcome_message[] = "Welcome to the chat server!\n";
        send(client_socket, welcome_message, strlen(welcome_message), 0);

        // Start a new thread to handle the client
        pthread_t thread;
        int *client_socket_ptr = malloc(sizeof(int));
        *client_socket_ptr = client_socket;
        if (pthread_create(&thread, NULL, receive_message_client, (void *)client_socket_ptr) != 0) {
            perror("Error creating thread");
            close(client_socket);
            continue;
        }
    }

    // Close the server socket
    close(server_socket);
}

// Main function
int main() {
    run_chat_server();
    return 0;
}