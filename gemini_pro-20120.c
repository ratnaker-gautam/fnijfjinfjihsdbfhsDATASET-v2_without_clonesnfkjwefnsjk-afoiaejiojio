//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number and buffer size
#define PORT 8080
#define BUFFER_SIZE 1024

// Define the server's response messages
char *welcome_message = "Welcome to the realm, fair traveler! Enter thy name and let us converse.";
char *goodbye_message = "Farewell, adventurer! May thy journey be filled with joy and adventure.";

// Create the server socket
int create_server_socket() {
    int server_socket;
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create server socket");
        exit(1);
    }
    return server_socket;
}

// Bind the server socket to the port
void bind_server_socket(int server_socket) {
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("Could not bind server socket to port");
        exit(1);
    }
}

// Listen for incoming connections
void listen_for_connections(int server_socket) {
    if (listen(server_socket, 5) == -1) {
        perror("Could not listen for connections");
        exit(1);
    }
}

// Accept an incoming connection
int accept_connection(int server_socket) {
    int client_socket;
    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
        perror("Could not accept connection");
        exit(1);
    }
    return client_socket;
}

// Read a message from the client
char *read_message(int client_socket) {
    char *message;
    message = (char *) malloc(BUFFER_SIZE);
    if (recv(client_socket, message, BUFFER_SIZE, 0) == -1) {
        perror("Could not read message from client");
        exit(1);
    }
    return message;
}

// Send a message to the client
void send_message(int client_socket, char *message) {
    if (send(client_socket, message, strlen(message), 0) == -1) {
        perror("Could not send message to client");
        exit(1);
    }
}

// Close the client socket
void close_client_socket(int client_socket) {
    close(client_socket);
}

// Chat with the client
void chat(int client_socket) {
    char *message;
    // Send the welcome message
    send_message(client_socket, welcome_message);
    // Loop until the client sends the goodbye message
    while (1) {
        // Read the message from the client
        message = read_message(client_socket);
        // Check if the message is the goodbye message
        if (strcmp(message, "goodbye") == 0) {
            // Send the goodbye message
            send_message(client_socket, goodbye_message);
            break;
        }
        // Otherwise, send the message back to the client
        send_message(client_socket, message);
    }
}

// Main function
int main() {
    int server_socket;
    int client_socket;
    // Create the server socket
    server_socket = create_server_socket();
    // Bind the server socket to the port
    bind_server_socket(server_socket);
    // Listen for incoming connections
    listen_for_connections(server_socket);
    // Accept an incoming connection
    client_socket = accept_connection(server_socket);
    // Chat with the client
    chat(client_socket);
    // Close the client socket
    close_client_socket(client_socket);
    return 0;
}