//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: grateful
// A modest C chat server that expresses gratitude for its users' presence.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 1024

// A heartfelt welcome message for our esteemed clients.
const char* welcome_message = "Dearest client, we are eternally grateful for your gracious presence. Please feel free to share your thoughts and emotions with us.";

// A humble function to handle client connections.
void handle_client(int client_socket) {
    char message[MAX_MESSAGE_LENGTH];
    while (recv(client_socket, message, sizeof(message), 0) > 0) {
        printf("Received message from client: %s\n", message);
        // Expressing our deepest gratitude for the client's message.
        char response[MAX_MESSAGE_LENGTH];
        sprintf(response, "Thank you for sharing, dear client. Your words are a source of joy and inspiration to us.");
        send(client_socket, response, strlen(response), 0);
    }
}

int main() {
    // Creating a socket to listen for incoming connections.
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }
    
    // Setting up the server address.
    struct sockaddr_in server_address;
    bzero(&server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(PORT);
    
    // Binding the socket to the server address.
    if (bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address)) < 0) {
        perror("Failed to bind socket");
        exit(EXIT_FAILURE);
    }
    
    // Listening for incoming connections.
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Failed to listen for connections");
        exit(EXIT_FAILURE);
    }
    
    // Expressing our gratitude for the opportunity to serve our clients.
    printf("Server is now listening on port %d. We are honored to be in your presence.\n", PORT);
    
    while (1) {
        // Accepting incoming connections.
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }
        
        // Sending a heartfelt welcome message to the new client.
        send(client_socket, welcome_message, strlen(welcome_message), 0);
        
        // Spawning a dedicated thread to handle the client connection.
        pthread_t client_thread;
        pthread_create(&client_thread, NULL, (void*) handle_client, (void*) client_socket);
    }
    
    // Closing the server socket.
    close(server_socket);
    return EXIT_SUCCESS;
}