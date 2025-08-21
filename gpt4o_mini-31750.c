//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <errno.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Clear buffer
    memset(buffer, 0, sizeof(buffer));

    // Receive message from client
    bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

    if (bytes_read < 0) {
        perror("Error reading from client socket");
        close(client_socket);
        exit(EXIT_FAILURE);
    } else if (bytes_read == 0) {
        printf("Client disconnected.\n");
        close(client_socket);
        return;
    }

    // Print received message
    printf("Received from client: %s\n", buffer);

    // Respond to client
    char *response = "Message received.";
    send(client_socket, response, strlen(response), 0);
    printf("Response sent to client.\n");
}

int main() {
    int server_socket, client_socket, max_sd, sd, activity;
    struct sockaddr_in address;
    fd_set read_fds;
    int opt = 1;
    int addrlen = sizeof(address);
    int client_sockets[MAX_CLIENTS] = {0}; // Array to store client sockets

    // Create socket file descriptor
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        FD_ZERO(&read_fds); // Clear the set

        // Add server socket to the set
        FD_SET(server_socket, &read_fds);
        max_sd = server_socket;

        // Add child sockets to set
        for (int i = 0; i < MAX_CLIENTS; i++) {
            sd = client_sockets[i];

            // If valid socket descriptor then add to read list
            if (sd > 0) {
                FD_SET(sd, &read_fds);
            }

            // Keep track of the maximum socket descriptor
            if (sd > max_sd) {
                max_sd = sd;
            }
        }

        // Wait for an activity on one of the sockets
        activity = select(max_sd + 1, &read_fds, NULL, NULL, NULL);
        if (activity < 0) {
            perror("Select error");
        }

        // If something happened on the master socket, then it is an incoming connection
        if (FD_ISSET(server_socket, &read_fds)) {
            if ((client_socket = accept(server_socket, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
                perror("Accept error");
                exit(EXIT_FAILURE);
            }

            printf("New connection, socket fd is %d, ip is :%s, port : %d\n", client_socket, inet_ntoa(address.sin_addr), ntohs(address.sin_port));

            // Add new socket to array of sockets
            for (int i = 0; i < MAX_CLIENTS; i++) {
                // If position is empty
                if (client_sockets[i] == 0) {
                    client_sockets[i] = client_socket;
                    printf("Adding to list of sockets as %d\n", i);
                    break;
                }
            }
        }

        // Handle communication with clients
        for (int i = 0; i < MAX_CLIENTS; i++) {
            sd = client_sockets[i];

            if (FD_ISSET(sd, &read_fds)) {
                handle_client(sd);
                client_sockets[i] = 0; // Clear socket if client is disconnected
            }
        }
    }

    // Clean up
    close(server_socket);
    return 0;
}