//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 10

void *handle_client(void *client_socket);

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    socklen_t address_len = sizeof(address);
    
    // Create a TCP socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    // Accept and handle incoming clients in a loop
    while (1) {
        if ((client_socket = accept(server_fd, (struct sockaddr *)&address, &address_len)) < 0) {
            perror("Accept failed");
            continue;
        }
        
        printf("Accepted a new connection\n");

        // Create a thread for each new client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)client_socket) != 0) {
            perror("Could not create thread");
            close(client_socket);
        }
        
        // Detach the thread so we don't have to join it later
        pthread_detach(thread_id);
    }

    // Close the server socket
    close(server_fd);
    return 0;
}

void *handle_client(void *client_socket) {
    int socket = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    int read_size;

    // Communicate with the client
    while ((read_size = read(socket, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[read_size] = '\0';  // Null terminate the string
        printf("Received from client: %s\n", buffer);
        send(socket, buffer, read_size, 0);  // Echo back the message
    }

    if (read_size == 0) {
        printf("Client disconnected\n");
    } else {
        perror("Read failed");
    }

    close(socket);
    return NULL;
}