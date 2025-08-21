//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define BACKLOG 5

void *handle_client(void *client_socket);
void error_handling(const char *message);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("Socket creation failed");
    }

    // Bind the socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error_handling("Set socket options failed");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_handling("Bind failed");
    }

    // Start listening for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        error_handling("Listen failed");
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept a new client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen)) < 0) {
            error_handling("Accept failed");
        }

        printf("New client connected: socket fd %d, ip %s, port %d\n",
               new_socket, inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        // Create a new thread to handle the client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)new_socket) != 0) {
            error_handling("Thread creation failed");
        }
        pthread_detach(thread_id);  // Detach thread to free resources on exit
    }

    close(server_fd);
    return 0;
}

void *handle_client(void *client_socket) {
    int sock = (intptr_t)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the string
        printf("Received: %s", buffer);
        write(sock, buffer, bytes_read); // Echo the message back to the client
    }

    if (bytes_read == 0) {
        printf("Client disconnected: socket fd %d\n", sock);
    } else {
        perror("Read error");
    }

    close(sock);
    return NULL;
}

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}