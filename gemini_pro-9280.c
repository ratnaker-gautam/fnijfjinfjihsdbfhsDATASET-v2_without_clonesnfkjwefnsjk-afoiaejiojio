//GEMINI-pro DATASET v1.0 Category: Networking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <signal.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;

    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating server socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("Error binding server socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    client_socket = accept(server_socket, (struct sockaddr *) &client_address, (socklen_t *) sizeof(client_address));
    if (client_socket < 0) {
        perror("Error accepting incoming connection");
        exit(EXIT_FAILURE);
    }

    // Create a child process to handle the connection
    pid_t child_pid = fork();
    if (child_pid < 0) {
        perror("Error creating child process");
        exit(EXIT_FAILURE);
    }

    // In the child process, handle the connection
    if (child_pid == 0) {
        close(server_socket);

        // Read data from the client
        char buffer[BUFFER_SIZE];
        while (1) {
            bzero(buffer, BUFFER_SIZE);
            int bytes_received = read(client_socket, buffer, BUFFER_SIZE);
            if (bytes_received < 0) {
                perror("Error reading from client");
                break;
            }

            // Write data to the client
            if (write(client_socket, buffer, bytes_received) < 0) {
                perror("Error writing to client");
                break;
            }
        }

        close(client_socket);
        exit(EXIT_SUCCESS);
    }

    // In the parent process, close the client socket and continue listening for incoming connections
    close(client_socket);
}