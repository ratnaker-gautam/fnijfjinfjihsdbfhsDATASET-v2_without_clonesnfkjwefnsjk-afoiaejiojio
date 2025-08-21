//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

void *client_handler(void *arg);
void broadcast_message(const char *message, int exclude_sock);
void handle_error(const char *message);

int client_sockets[MAX_CLIENTS];

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        handle_error("Socket failed");
    }
    
    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        handle_error("setsockopt");
    }
    
    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        handle_error("Bind failed");
    }
    printf("Server is listening on port %d\n", PORT);
    
    // Start listening
    if (listen(server_fd, 3) < 0) {
        handle_error("Listen");
    }
    
    // Initialize client sockets
    memset(client_sockets, 0, sizeof(client_sockets));
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            handle_error("Accept");
        }
        
        printf("New client connected: Socket FD %d\n", new_socket);
        
        // Find a free slot in client_sockets
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = new_socket;
                break;
            }
        }
        
        // Create a thread for the new client
        pthread_t tid;
        if (pthread_create(&tid, NULL, client_handler, (void *)&new_socket) != 0) {
            perror("Could not create thread");
        }
    }
    
    return 0;
}

void *client_handler(void *arg) {
    int sock = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0';  // Null-terminate the string
        printf("Message from client %d: %s", sock, buffer);
        
        // Broadcast the message to other clients
        broadcast_message(buffer, sock);
    }

    // Remove client from the list
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] == sock) {
            client_sockets[i] = 0;
            break;
        }
    }

    printf("Client disconnected: Socket FD %d\n", sock);
    close(sock);
    return NULL;
}

void broadcast_message(const char *message, int exclude_sock) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        // Send the message to all clients except the sender
        if (client_sockets[i] != 0 && client_sockets[i] != exclude_sock) {
            write(client_sockets[i], message, strlen(message));
        }
    }
}

void handle_error(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}