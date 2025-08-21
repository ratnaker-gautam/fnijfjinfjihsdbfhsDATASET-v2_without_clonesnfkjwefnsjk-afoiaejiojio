//Falcon2-11B DATASET v1.0 Category: Networking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to accept incoming connection and send data to client
void accept_client(int server_fd) {
    int new_socket;
    struct sockaddr_in client_addr;
    int addrlen = sizeof(client_addr);

    // Accept new connection from client
    new_socket = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (new_socket == -1) {
        perror("Error accepting client connection");
        exit(EXIT_FAILURE);
    }

    // Read data from client
    char buffer[1024];
    while (1) {
        int bytes_read = read(new_socket, buffer, sizeof(buffer));
        if (bytes_read == -1) {
            perror("Error reading from client");
            exit(EXIT_FAILURE);
        }
        printf("Received message from client: %s\n", buffer);

        // Send response back to client
        char response[1024];
        snprintf(response, sizeof(response), "Message received, sending back: %s", buffer);
        write(new_socket, response, strlen(response));
    }

    // Close the connection
    close(new_socket);
}

int main(int argc, char *argv[]) {
    int server_fd, new_socket;
    struct sockaddr_in server_addr;
    int addrlen = sizeof(server_addr);

    // Create socket for server
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Fill server address information
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket to address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) == -1) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections and send data to client
    while (1) {
        accept_client(server_fd);
    }

    // Close the socket
    close(server_fd);
    return 0;
}