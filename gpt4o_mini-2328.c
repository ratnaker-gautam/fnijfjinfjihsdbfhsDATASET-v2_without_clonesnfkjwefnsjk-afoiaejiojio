//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

// Structure to hold the client information
typedef struct {
    int socket;
    struct sockaddr_in address;
    int addr_len;
} client_info_t;

// Function to handle communication with a client
void *client_handler(void *arg) {
    client_info_t *client = (client_info_t *)arg;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("Client connected: %s:%d\n", 
           inet_ntoa(client->address.sin_addr), 
           ntohs(client->address.sin_port));

    // Communication loop
    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        bytes_read = recv(client->socket, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read <= 0) {
            printf("Client disconnected: %s:%d\n", 
                   inet_ntoa(client->address.sin_addr), 
                   ntohs(client->address.sin_port));
            break;
        }
        printf("Received from %s:%d: %s\n", 
               inet_ntoa(client->address.sin_addr), 
               ntohs(client->address.sin_port), 
               buffer);
        
        // Echo the message back to the client
        send(client->socket, buffer, bytes_read, 0);
    }

    // Closing the socket
    close(client->socket);
    free(client);
    return NULL;
}

int main() {
    int server_socket, new_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_addr_len = sizeof(client_address);

    // Creating the server socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Binding the socket to the port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Main loop to accept clients
    while (1) {
        client_info_t *client = malloc(sizeof(client_info_t));
        if (!client) {
            perror("Memory allocation for client failed");
            continue;
        }

        // Accepting a new client connection
        client->socket = accept(server_socket, (struct sockaddr *)&client->address, &client_addr_len);
        if (client->socket < 0) {
            perror("Client accept failed");
            free(client);
            continue;
        }

        pthread_t tid;
        // Creating a new thread for the connected client
        if (pthread_create(&tid, NULL, client_handler, client) != 0) {
            perror("Thread creation failed");
            free(client);
        }
        pthread_detach(tid); // Detach the thread to free resources on exit
    }

    // Closing server socket
    close(server_socket);
    return 0;
}