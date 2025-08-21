//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 8080

// Function to print error messages and exit the program
void error(const char* msg) {
    perror(msg);
    exit(1);
}

// Function to handle client requests
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received = 0;

    while (1) {
        // Receive data from client
        bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);

        // Check if connection is closed
        if (bytes_received == 0) {
            printf("Client %d disconnected\n", client_socket);
            close(client_socket);
            break;
        }

        // Send data back to client
        send(client_socket, buffer, bytes_received, 0);
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        error("Error creating socket");
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error("Error binding socket");
    }

    // Listen on socket
    if (listen(server_socket, 5) == -1) {
        error("Error listening on socket");
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accept client connection
        socklen_t client_size = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_size);

        if (client_socket == -1) {
            error("Error accepting client connection");
        }

        printf("Client %d connected\n", client_socket);

        // Spawn thread to handle client request
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void*)handle_client, (void*)&client_socket);
    }

    return 0;
}