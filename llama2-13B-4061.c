//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_MESSAGE_LENGTH 1024

struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
    char username[50];
};

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_MESSAGE_LENGTH];
    struct client_info clients[MAX_CLIENT_CONNECTIONS];
    int client_count = 0;

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind the server socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Store the client information in the clients array
        clients[client_count].sock = client_fd;
        inet_ntop(AF_INET, &client_addr.sin_addr, clients[client_count].ip_addr, sizeof(clients[client_count].ip_addr));
        strcpy(clients[client_count].username, " anonymous");
        client_count++;

        // Handle the client connection
        while (1) {
            // Receive a message from the client
            recv(client_fd, buffer, MAX_MESSAGE_LENGTH, 0);

            // Print the received message
            printf("Received message from %s: %s\n", clients[client_count - 1].ip_addr, buffer);

            // Send a response message to the client
            send(client_fd, "Hello, anonymous!", 13, 0);

            // Check if the client wants to disconnect
            if (strcmp(buffer, "disconnect") == 0) {
                break;
            }
        }

        // Close the client socket and free the client information
        close(client_fd);
        clients[client_count - 1].sock = 0;
        client_count--;
    }

    // Close the server socket
    close(server_fd);

    return 0;
}