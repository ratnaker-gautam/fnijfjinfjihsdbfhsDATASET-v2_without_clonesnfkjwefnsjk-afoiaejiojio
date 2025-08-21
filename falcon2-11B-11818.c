//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

// Function to check if a client has disconnected
void client_disconnected(int client_socket) {
    close(client_socket);
    printf("Client disconnected.\n");
}

// Function to handle messages from clients
void handle_client(int client_socket, char *client_address, char *client_message) {
    int total_clients = 0;
    char message[255];

    while (1) {
        // Send client address and message to all connected clients
        for (int i = 0; i < total_clients; i++) {
            send(client_socket, client_address, strlen(client_address), 0);
            send(client_socket, client_message, strlen(client_message), 0);
        }

        // Receive and print message from client
        bzero(message, 255);
        recv(client_socket, message, 255, 0);
        printf("%s: %s\n", client_address, message);

        // Check if client has disconnected
        if (strcmp(message, "quit") == 0) {
            client_disconnected(client_socket);
            break;
        }

        // Send message back to client
        bzero(message, 255);
        sprintf(message, "%s: %s", client_address, client_message);
        send(client_socket, message, strlen(message), 0);
    }
}

// Main function
int main() {
    // Initialize server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Server socket creation failed");
        return 1;
    }

    // Set up server socket address structure
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(8888);

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("Server socket binding failed");
        return 1;
    }

    // Listen for client connections
    if (listen(server_socket, 5) == -1) {
        perror("Server socket listening failed");
        return 1;
    }

    // Accept client connections
    while (1) {
        // Accept client connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("Client socket accepting failed");
            return 1;
        }

        // Get client address and message
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        if (getsockname(client_socket, (struct sockaddr*)&client_address, &client_address_len) == -1) {
            perror("Client socket getsockname failed");
            close(client_socket);
            continue;
        }
        char client_message[255];
        if (recv(client_socket, client_message, 255, 0) == -1) {
            perror("Client socket recv failed");
            close(client_socket);
            continue;
        }

        // Handle client connection
        handle_client(client_socket, inet_ntoa(client_address.sin_addr), client_message);

        // Clean up client socket
        close(client_socket);
    }

    close(server_socket);
    return 0;
}