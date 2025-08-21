//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: intelligent
// A simple and intelligent C chat server example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum number of clients that can connect to the server
#define MAX_CLIENTS 10

// Define the maximum size of a message that a client can send
#define MAX_MSG_SIZE 1024

// Structure to represent a client
typedef struct client {
    int sockfd; // Socket descriptor
    char name[MAX_MSG_SIZE]; // Client name
} client_t;

// Array of clients
static client_t clients[MAX_CLIENTS];

// Main function
int main() {
    // Create a socket for the server
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
        perror("Error setting socket options");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_sockfd, MAX_CLIENTS) == -1) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }

    // Main server loop
    while (1) {
        // Accept incoming connections
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("Error accepting connection");
            continue;
        }

        // Get the client's name
        char client_name[MAX_MSG_SIZE];
        if (recv(client_sockfd, client_name, MAX_MSG_SIZE, 0) == -1) {
            perror("Error receiving client name");
            continue;
        }

        // Add the client to the array of clients
        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == 0) {
                clients[i].sockfd = client_sockfd;
                strcpy(clients[i].name, client_name);
                break;
            }
        }

        // Send a welcome message to the client
        char welcome_msg[MAX_MSG_SIZE];
        sprintf(welcome_msg, "Welcome to the chat server, %s!", client_name);
        if (send(client_sockfd, welcome_msg, strlen(welcome_msg), 0) == -1) {
            perror("Error sending welcome message");
            continue;
        }

        // Broadcast the new client's name to all other clients
        char broadcast_msg[MAX_MSG_SIZE];
        sprintf(broadcast_msg, "%s has joined the chat!", client_name);
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd != 0 && clients[i].sockfd != client_sockfd) {
                if (send(clients[i].sockfd, broadcast_msg, strlen(broadcast_msg), 0) == -1) {
                    perror("Error broadcasting new client's name");
                    continue;
                }
            }
        }

        // Handle client messages
        while (1) {
            char msg[MAX_MSG_SIZE];
            if (recv(client_sockfd, msg, MAX_MSG_SIZE, 0) == -1) {
                perror("Error receiving message");
                break;
            }

            // Check if the client has disconnected
            if (strcmp(msg, "quit") == 0) {
                break;
            }

            // Broadcast the message to all other clients
            for (i = 0; i < MAX_CLIENTS; i++) {
                if (clients[i].sockfd != 0 && clients[i].sockfd != client_sockfd) {
                    if (send(clients[i].sockfd, msg, strlen(msg), 0) == -1) {
                        perror("Error broadcasting message");
                        continue;
                    }
                }
            }
        }

        // Remove the client from the array of clients
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd == client_sockfd) {
                clients[i].sockfd = 0;
                strcpy(clients[i].name, "");
                break;
            }
        }

        // Broadcast the client's departure to all other clients
        char departure_msg[MAX_MSG_SIZE];
        sprintf(departure_msg, "%s has left the chat!", client_name);
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].sockfd != 0) {
                if (send(clients[i].sockfd, departure_msg, strlen(departure_msg), 0) == -1) {
                    perror("Error broadcasting client's departure");
                    continue;
                }
            }
        }
    }

    // Close the server socket
    close(server_sockfd);

    return 0;
}