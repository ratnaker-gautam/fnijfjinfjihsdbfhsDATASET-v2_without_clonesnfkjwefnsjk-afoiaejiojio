//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket, client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int n;

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding server socket");
        exit(1);
    }

    // Listen for connections
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept connections
    while (1) {
        client_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &client_len);
        if (client_socket < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Handle the connection in a separate thread
        pid_t pid = fork();
        if (pid == 0) {
            // Child process
            close(server_socket);

            // Receive data from the client
            while ((n = read(client_socket, buffer, BUFFER_SIZE)) > 0) {
                // Echo the data back to the client
                write(client_socket, buffer, n);
            }

            // Close the client socket
            close(client_socket);

            exit(0);
        } else if (pid > 0) {
            // Parent process
            close(client_socket);
        } else {
            // Error creating child process
            perror("Error creating child process");
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}