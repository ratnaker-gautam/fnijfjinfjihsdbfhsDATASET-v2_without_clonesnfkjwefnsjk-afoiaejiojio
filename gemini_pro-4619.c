//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

// Server port
#define PORT 8080

// Maximum number of clients
#define MAX_CLIENTS 10

// Maximum message length
#define MAX_MESSAGE_LENGTH 1024

// Client structure
typedef struct client {
    int socket;
    char name[MAX_MESSAGE_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} client_t;

// Client array
client_t clients[MAX_CLIENTS];

// Main function
int main() {
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main loop
    while (1) {
        // Accept incoming connections
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Add the client to the client array
        int i;
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket == 0) {
                clients[i].socket = client_socket;
                strcpy(clients[i].name, "Anonymous");
                strcpy(clients[i].message, "");
                break;
            }
        }

        // Send a welcome message to the client
        char welcome_message[] = "Welcome to the chat server!\n";
        if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
            perror("send");
            continue;
        }

        // Receive messages from the client
        while (1) {
            // Receive a message from the client
            char message[MAX_MESSAGE_LENGTH];
            int message_length = recv(client_socket, message, sizeof(message), 0);
            if (message_length <= 0) {
                // The client has disconnected
                break;
            }

            // Parse the message
            char command[MAX_MESSAGE_LENGTH];
            char argument[MAX_MESSAGE_LENGTH];
            sscanf(message, "%s %s", command, argument);

            // Handle the command
            if (strcmp(command, "NAME") == 0) {
                // Change the client's name
                strcpy(clients[i].name, argument);
            } else if (strcmp(command, "MESSAGE") == 0) {
                // Send a message to all clients
                int j;
                for (j = 0; j < MAX_CLIENTS; j++) {
                    if (clients[j].socket != 0 && clients[j].socket != client_socket) {
                        char message_to_send[MAX_MESSAGE_LENGTH];
                        sprintf(message_to_send, "%s: %s\n", clients[i].name, message);
                        if (send(clients[j].socket, message_to_send, strlen(message_to_send), 0) == -1) {
                            perror("send");
                            continue;
                        }
                    }
                }
            } else {
                // Unknown command
                char error_message[] = "Unknown command\n";
                if (send(client_socket, error_message, strlen(error_message), 0) == -1) {
                    perror("send");
                    continue;
                }
            }
        }

        // Close the client socket
        close(client_socket);

        // Remove the client from the client array
        for (i = 0; i < MAX_CLIENTS; i++) {
            if (clients[i].socket == client_socket) {
                clients[i].socket = 0;
                break;
            }
        }
    }

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}