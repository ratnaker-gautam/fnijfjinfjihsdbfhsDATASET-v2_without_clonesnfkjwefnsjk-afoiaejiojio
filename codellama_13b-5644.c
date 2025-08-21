//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: excited
// A unique C Chat server example program in an excited style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8888
#define MAX_CLIENTS 10
#define MAX_BUFFER 256

// Client structure
typedef struct {
    int sockfd;
    struct sockaddr_in address;
    char name[MAX_BUFFER];
} client_t;

// Chat message structure
typedef struct {
    char message[MAX_BUFFER];
    char sender[MAX_BUFFER];
} chat_message_t;

// Global variables
int server_sockfd;
client_t clients[MAX_CLIENTS];
int num_clients = 0;

// Function prototypes
void broadcast(char* message);
void handle_client(int client_sockfd, struct sockaddr_in* client_address);

// Main function
int main() {
    // Initialize server socket
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set server address and port
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind server socket to address and port
    if (bind(server_sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
        perror("Bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sockfd, MAX_CLIENTS) == -1) {
        perror("Listen failed");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_address_len = sizeof(client_address);
        int client_sockfd = accept(server_sockfd, (struct sockaddr*)&client_address, &client_address_len);
        if (client_sockfd == -1) {
            perror("Accept failed");
            continue;
        }

        // Handle client connection
        handle_client(client_sockfd, &client_address);
    }

    return 0;
}

// Broadcast message to all clients
void broadcast(char* message) {
    for (int i = 0; i < num_clients; i++) {
        write(clients[i].sockfd, message, strlen(message));
    }
}

// Handle client connection
void handle_client(int client_sockfd, struct sockaddr_in* client_address) {
    // Add client to list of clients
    clients[num_clients].sockfd = client_sockfd;
    clients[num_clients].address = *client_address;
    strcpy(clients[num_clients].name, "Guest");
    num_clients++;

    // Receive and process messages from client
    while (1) {
        chat_message_t message;
        if (read(client_sockfd, &message, sizeof(chat_message_t)) == -1) {
            perror("Read failed");
            break;
        }

        // Broadcast message to all clients
        broadcast(message.message);
    }

    // Remove client from list of clients
    num_clients--;
}