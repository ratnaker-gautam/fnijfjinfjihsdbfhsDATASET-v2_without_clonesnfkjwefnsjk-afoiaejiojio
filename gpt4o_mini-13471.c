//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void* handle_client(void* arg);
void error(const char* msg);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("Socket failed");
    }
    
    // Set options for the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt");
    }
    
    // Set address structure 
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        error("Bind failed");
    }
    
    // Start listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        error("Listen failed");
    }
    
    printf("Server started. Listening on port %d...\n", PORT);
    
    // Accept clients in a loop
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
            error("Accept failed");
        }
        
        // Create a new thread to handle the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void*)(intptr_t)new_socket) != 0) {
            error("Failed to create thread");
        }
        
        // Detach the thread to avoid memory leaks
        pthread_detach(thread_id);
    }

    return 0;
}

void* handle_client(void* arg) {
    int client_socket = (intptr_t)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;
    
    printf("Client connected: socket %d\n", client_socket);
    
    // Communicate with the client
    while ((bytes_read = read(client_socket, buffer, BUFFER_SIZE)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Received from client: %s", buffer);
        
        // Echo back to the client
        send(client_socket, buffer, bytes_read, 0);
    }
    
    // Closing the socket
    close(client_socket);
    printf("Client disconnected: socket %d\n", client_socket);
    return NULL;
}

void error(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}