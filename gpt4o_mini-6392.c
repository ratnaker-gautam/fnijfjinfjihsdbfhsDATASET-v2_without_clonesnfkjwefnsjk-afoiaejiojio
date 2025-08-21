//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

// Array to hold client sockets
int client_sockets[MAX_CLIENTS];
int client_count = 0;

void *handle_client(void *arg) {
    int sock = *((int *)arg);
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        printf("Client message: %s", buffer);
        
        // Broadcast the message to all clients
        for (int i = 0; i < client_count; i++) {
            if (client_sockets[i] != sock) {  // Don't send the message back to the sender
                write(client_sockets[i], buffer, bytes_read);
            }
        }
    }

    // Remove the client from the list on disconnect
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] == sock) {
            close(sock);
            client_sockets[i] = client_sockets[--client_count]; // Replace with last socket
            break;
        }
    }
    return NULL;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    pthread_t thread_id;

    // Initialize client_sockets array
    memset(client_sockets, 0, sizeof(client_sockets));

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Chat server started on port %d\n", PORT);

    while (1) {
        // Accepting new connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Check if maximum clients are reached
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count++] = new_socket;
            printf("New client connected! Total clients: %d\n", client_count);
            // Create a new thread for the client
            pthread_create(&thread_id, NULL, handle_client, &new_socket);
            pthread_detach(thread_id); // Detach the thread to free resources
        } else {
            printf("Max clients reached. Rejecting new client.\n");
            close(new_socket);
        }
    }

    return 0;
}