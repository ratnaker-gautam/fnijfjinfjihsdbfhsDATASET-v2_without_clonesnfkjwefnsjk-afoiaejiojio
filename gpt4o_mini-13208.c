//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int client_sockets[MAX_CLIENTS];
int total_clients = 0;

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while((bytes_read = read(sock, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0';
        
        printf("Client: %s", buffer);
        
        // Broadcast the message to all clients
        for (int i = 0; i < total_clients; i++) {
            if (client_sockets[i] != sock) {
                send(client_sockets[i], buffer, bytes_read, 0);
            }
        }
    }

    // Remove the client from the list and close the socket
    for (int i = 0; i < total_clients; i++) {
        if (client_sockets[i] == sock) {
            close(sock);
            client_sockets[i] = client_sockets[total_clients - 1];
            total_clients--;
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
    pthread_t tid;

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Configure the server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                  (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: socket fd %d\n", new_socket);
        client_sockets[total_clients++] = new_socket;

        // Create a new thread for the client
        if (pthread_create(&tid, NULL, handle_client, (void *)&new_socket) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }

        // Detach thread
        pthread_detach(tid);
    }

    close(server_fd);
    return 0;
}