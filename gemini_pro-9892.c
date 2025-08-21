//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 9000
#define MAX_CLIENTS 10

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_size;
    char buffer[1024];
    int n;

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set the server address
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding server socket to server address");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_address_size = sizeof(client_address);
        client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_size);
        if (client_socket < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Send a welcome message to the client
        strcpy(buffer, "Welcome to the chat server!");
        n = send(client_socket, buffer, strlen(buffer), 0);
        if (n < 0) {
            perror("Error sending welcome message to client");
            close(client_socket);
            continue;
        }

        // Receive messages from the client
        while (1) {
            n = recv(client_socket, buffer, sizeof(buffer), 0);
            if (n < 0) {
                perror("Error receiving message from client");
                close(client_socket);
                break;
            } else if (n == 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            // Process the message
            printf("Client: %s\n", buffer);

            // Send a response to the client
            strcpy(buffer, "Server: Got your message!");
            n = send(client_socket, buffer, strlen(buffer), 0);
            if (n < 0) {
                perror("Error sending response to client");
                close(client_socket);
                break;
            }
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}