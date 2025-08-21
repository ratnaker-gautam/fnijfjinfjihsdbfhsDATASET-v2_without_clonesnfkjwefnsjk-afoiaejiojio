//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Welcome message to be sent to connected clients
#define WELCOME_MSG "Welcome to our awesome chat server! 🥳🎉\n"

// Maximum number of clients that can be connected simultaneously
#define MAX_CLIENTS 10

// Function to handle client connections
void handle_client(int client_socket) {
    char buffer[1024];
    int n;

    // Send welcome message to client
    write(client_socket, WELCOME_MSG, strlen(WELCOME_MSG));

    // Continuously read and echo messages from client
    while ((n = read(client_socket, buffer, sizeof(buffer))) > 0) {
        // Write the message back to the client, prefixed with their client ID
        char client_id[10];
        sprintf(client_id, "[Client %d]: ", client_socket);
        write(client_socket, client_id, strlen(client_id));
        write(client_socket, buffer, n);
    }

    // If read() returns 0, the client has closed the connection.
    // Clean up the socket and exit the loop.
    close(client_socket);
}

int main() {
    // Create a socket for listening to incoming connections
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address and port
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    printf("Yay! Our chat server is up and running. Let's party! 🚀🎉\n");

    // Main loop: keep accepting new clients and handling their connections
    while (1) {
        // Accept a new incoming connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("accept() failed");
            continue;
        }

        // Create a new thread to handle the client connection
        pthread_t tid;
        if (pthread_create(&tid, NULL, (void *) handle_client, (void *) client_socket) != 0) {
            perror("pthread_create() failed");
            close(client_socket);
            continue;
        }
    }

    // Close the server socket when the program exits
    close(server_socket);

    return EXIT_SUCCESS;
}