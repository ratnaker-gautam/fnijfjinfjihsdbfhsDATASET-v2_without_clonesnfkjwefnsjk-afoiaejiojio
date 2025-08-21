//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

int clients[MAX_CLIENTS];
int client_count = 0;

void* handle_client(void* client_socket) {
    int sock = *(int*)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Welcome message
    const char* welcome_msg = "Welcome to the happy chat server!\n";
    send(sock, welcome_msg, strlen(welcome_msg), 0);

    while ((bytes_read = recv(sock, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_read] = '\0';
        printf("Client says: %s", buffer);
        
        // Broadcast to all connected clients
        for (int i = 0; i < client_count; i++) {
            if (clients[i] != sock) {
                send(clients[i], buffer, bytes_read, 0);
            }
        }
    }

    // Remove client from the list
    for (int i = 0; i < client_count; i++) {
        if (clients[i] == sock) {
            clients[i] = clients[--client_count];
            break;
        }
    }

    close(sock);
    printf("A client has disconnected. Farewell!\n");
    return NULL;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    // Specify the address of the server
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Happy Chat Server is running on port %d! 🎉\n", PORT);
    
    while (1) {
        // Accept a new client
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Ensure we don't accept more than MAX_CLIENTS
        if (client_count < MAX_CLIENTS) {
            clients[client_count++] = new_socket; // Store client socket
            printf("A new client has connected! 🤗\n");

            // Create a new thread for handling this client
            pthread_t tid;
            pthread_create(&tid, NULL, handle_client, (void*)&new_socket);
            pthread_detach(tid); // Detach to prevent memory leaks
        } else {
            const char* msg = "Sorry, the chat is full. Please try again later.\n";
            send(new_socket, msg, strlen(msg), 0);
            close(new_socket);
            printf("A client was rejected due to the full capacity. 🙁\n");
        }
    }

    close(server_fd);
    return 0;
}