//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 100
#define MAX_BUFF_SIZE 1024

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[MAX_BUFF_SIZE];
    int nbytes;

    // Receive message from client
    nbytes = recv(client_socket, buffer, MAX_BUFF_SIZE, 0);
    if (nbytes < 0) {
        perror("Error receiving message from client");
        return;
    }

    // Print message from client
    printf("Client: %s\n", buffer);

    // Send message to client
    strcpy(buffer, "Message received");
    nbytes = send(client_socket, buffer, strlen(buffer), 0);
    if (nbytes < 0) {
        perror("Error sending message to client");
        return;
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    int i;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        return -1;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket to address");
        return -1;
    }

    // Listen for client connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Error listening for client connections");
        return -1;
    }

    // Main server loop
    while (1) {
        // Accept client connection
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Handle client connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, (void *(*)(void *))handle_client, (void *)client_socket);
        pthread_detach(thread);
    }

    // Close server socket
    close(server_socket);

    return 0;
}