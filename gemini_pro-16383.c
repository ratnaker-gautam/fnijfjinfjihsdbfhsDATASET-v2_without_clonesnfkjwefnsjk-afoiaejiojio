//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 100

struct client {
    int socket;
    struct sockaddr_in addr;
    pthread_t thread;
};

struct client clients[MAX_CLIENTS];
int num_clients = 0;

void *client_thread(void *arg) {
    struct client *client = (struct client *)arg;
    char buffer[1024];

    // Receive message from client
    int len = recv(client->socket, buffer, sizeof(buffer), 0);
    if (len <= 0) {
        perror("Error receiving message from client");
        close(client->socket);
        pthread_exit(NULL);
    }

    // Process message from client
    printf("Received message from client: %s\n", buffer);
    char *response = "Hello, client!";

    // Send response to client
    len = send(client->socket, response, strlen(response), 0);
    if (len <= 0) {
        perror("Error sending message to client");
        close(client->socket);
        pthread_exit(NULL);
    }

    // Close client socket
    close(client->socket);
    pthread_exit(NULL);
}

int main() {
    // Create server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set server socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) == -1) {
        perror("Error setting server socket options");
        exit(1);
    }

    // Bind server socket to port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding server socket to port");
        exit(1);
    }

    // Listen for client connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Error listening for client connections");
        exit(1);
    }

    // Accept client connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("Error accepting client connection");
            continue;
        }

        // Add client to list of clients
        clients[num_clients].socket = client_socket;
        clients[num_clients].addr = client_addr;
        num_clients++;

        // Create thread for client
        pthread_create(&clients[num_clients - 1].thread, NULL, client_thread, &clients[num_clients - 1]);
    }

    // Close server socket
    close(server_socket);

    return 0;
}