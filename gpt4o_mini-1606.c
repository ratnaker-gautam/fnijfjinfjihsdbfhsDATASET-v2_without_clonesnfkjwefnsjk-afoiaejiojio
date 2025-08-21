//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 5

typedef struct {
    int socket;
    struct sockaddr_in address;
} connection_t;

void *connection_handler(void *ptr);

int main() {
    int server_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_size = sizeof(client_address);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Configure server address struct
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error binding socket");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Error listening");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        connection_t *connection = malloc(sizeof(connection_t));
        if (!connection) {
            perror("Failed to allocate memory for connection");
            continue;
        }

        connection->socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size);
        if (connection->socket < 0) {
            perror("Error accepting connection");
            free(connection);
            continue;
        }

        // Log client IP
        printf("Connection accepted from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        pthread_t thread;
        if (pthread_create(&thread, NULL, connection_handler, connection) < 0) {
            perror("Error creating thread");
            free(connection);
            continue;
        }

        // Detach thread so it can handle itself
        pthread_detach(thread);
    }

    // Clean up
    close(server_socket);
    return 0;
}

void *connection_handler(void *ptr) {
    connection_t *connection = (connection_t *)ptr;
    char buffer[BUFFER_SIZE];
    int read_size;

    // Welcome message
    char *welcome_msg = "Welcome to the C Firewall Server!\n";
    send(connection->socket, welcome_msg, strlen(welcome_msg), 0);

    while ((read_size = recv(connection->socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[read_size] = '\0'; // null-terminate the received data
        printf("Received data: %s", buffer);

        // Simple firewall rule: block messages containing "block"
        if (strstr(buffer, "block") != NULL) {
            char *block_msg = "Access Denied: Your message contains forbidden content.\n";
            send(connection->socket, block_msg, strlen(block_msg), 0);
        } else {
            char *accepted_msg = "Your message has been accepted.\n";
            send(connection->socket, accepted_msg, strlen(accepted_msg), 0);
        }
    }

    if (read_size == 0) {
        printf("Client disconnected.\n");
    } else {
        perror("recv failed");
    }

    // Cleanup
    close(connection->socket);
    free(connection);
    return NULL;
}