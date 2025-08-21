//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

void *handle_client(void *socket_desc);

int main() {
    int server_fd, new_socket, client_socket[MAX_CLIENTS], activity, i, valread;
    int opt = 1;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Initialize all client_socket[] to 0 so not checked
    for (i = 0; i < MAX_CLIENTS; i++) {
        client_socket[i] = 0;
    }

    // Create server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Configure server address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    printf("Server started on port %d\n", PORT);

    // Start listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Waiting for connections...\n");
        
        // Accept incoming connections
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        
        printf("New connection established!\n");

        // Assign the new socket to the client_socket array
        for (i = 0; i < MAX_CLIENTS; i++) {
            // If spot is available
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                printf("Client added to list at position: %d\n", i);
                break;
            }
        }

        // Create a new thread for the client
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *)&new_socket) < 0) {
            perror("Thread creation failed");
            exit(EXIT_FAILURE);
        }
        printf("Handler assigned to client socket %d\n", new_socket);
    }
    
    return 0;
}

void *handle_client(void *socket_desc) {
    int sock = *(int *)socket_desc;
    int valread;
    char buffer[BUFFER_SIZE];

    // Loop to receive messages from the client
    while ((valread = read(sock, buffer, BUFFER_SIZE)) > 0) {
        // Null terminate the received data
        buffer[valread] = '\0';
        printf("Message received from client: %s\n", buffer);

        // Simply echo the message back
        send(sock, buffer, strlen(buffer), 0);
        printf("Message echoed back to client.\n");
    }
    
    // Cleanup
    if (valread == 0) {
        printf("Client disconnected.\n");
        close(sock);
    } else {
        perror("Read error");
    }

    return 0;
}