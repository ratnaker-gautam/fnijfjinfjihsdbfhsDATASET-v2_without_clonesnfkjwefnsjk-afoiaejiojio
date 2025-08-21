//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

#define MAX_CLIENTS 100
#define MAX_BUFFER_SIZE 1024

// Thread function to handle client connections
void* handle_client(void* arg) {
    int client_socket = (int) arg;
    char buffer[MAX_BUFFER_SIZE];
    int recv_bytes;

    // Receive data from client
    while ((recv_bytes = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0)) > 0) {
        // Process client data here...

        // Echo back the data to the client
        send(client_socket, buffer, recv_bytes, 0);
    }

    // Close client socket
    close(client_socket);
    pthread_exit(NULL);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    pthread_t threads[MAX_CLIENTS];
    int thread_count = 0;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        return -1;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        return -1;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        return -1;
    }

    // Main loop: accept connections and spawn threads
    while (1) {
        // Accept incoming connection
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr*) &client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Spawn a new thread to handle the client connection
        if (pthread_create(&threads[thread_count], NULL, handle_client, (void*) client_socket) != 0) {
            perror("Error creating thread");
            continue;
        }

        thread_count++;
    }

    // Close server socket
    close(server_socket);

    // Join all threads
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}