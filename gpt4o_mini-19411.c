//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

typedef struct {
    int socket;
    struct sockaddr_in address;
} client_connection;

void handle_client(client_connection *client) {
    char buffer[BUFFER_SIZE] = {0};
    int bytes_read = read(client->socket, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
        perror("Error reading from socket");
    } else {
        printf("Received from client: %s\n", buffer);
        char *response = "Message Received!";
        send(client->socket, response, strlen(response), 0);
        printf("Response sent to client\n");
    }
    close(client->socket);
    free(client);
}

void initialize_firewall() {
    // Logic to initialize firewall rules can be developed here.
    printf("Initializing firewall rules...\n");
    // As a placeholder, we may add logic to allow only certain IPs.
}

int main() {
    int server_fd, opt = 1;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set options for the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Define the address of the server
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // Initialize firewall rules
    initialize_firewall();

    printf("Firewall is up, server listening on port %d\n", PORT);

    while (1) {
        client_connection *client = malloc(sizeof(client_connection));
        if (!client) {
            perror("Failed to allocate memory for client connection");
            continue;
        }

        // Accept connection from client
        if ((client->socket = accept(server_fd, (struct sockaddr *)&client->address, (socklen_t *)&addrlen)) < 0) {
            perror("Accept failed");
            free(client);
            continue;
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client->address.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Accepted connection from %s:%d\n", client_ip, ntohs(client->address.sin_port));

        // Handling client in a new thread (could be implemented with pthread in a practical server)
        handle_client(client);
    }

    close(server_fd);
    return 0;
}