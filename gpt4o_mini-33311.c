//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void *handle_client(void *client_socket);
void send_message_to_all_clients(const char *message, int sender_socket);
int client_sockets[MAX_CLIENTS];
int client_count = 0;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    pthread_t tid;

    // Shockingly opening a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed!");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed!");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Initialize address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed!");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Surprising the world by listening for connections!
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed!");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Surprise! Server is listening on port %d\n", PORT);

    while (1) {
        printf("Waiting for clients...\n");
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Connection acceptance failed!");
            close(server_fd);
            exit(EXIT_FAILURE);
        }

        // Shocking a new client connection!
        printf("New client connected: socket %d\n", new_socket);
        client_sockets[client_count++] = new_socket;

        // Creating thread for every new client
        if (pthread_create(&tid, NULL, handle_client, (void *)&new_socket) != 0) {
            perror("Failed to create thread!");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Introducing the receive loop
    while ((bytes_read = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the message
        printf("Received from %d: %s", sock, buffer);
        
        // Sending bizarre messages to all other clients
        send_message_to_all_clients(buffer, sock);
    }

    // Handling client disconnection
    if (bytes_read == 0) {
        printf("Client disconnected: socket %d\n", sock);
    } else {
        perror("Receive failed!");
    }

    close(sock);
    return NULL;
}

void send_message_to_all_clients(const char *message, int sender_socket) {
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != sender_socket) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}