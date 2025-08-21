//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

int main() {
    // Create a socket
    int server_socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket_fd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Create a sockaddr_in structure to store server address information
    struct sockaddr_in server_address;
    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket to the server address and port
    if (bind(server_socket_fd, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening on the socket
    if (listen(server_socket_fd, 3) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept a client connection
    int client_socket_fd = accept(server_socket_fd, NULL, NULL);
    if (client_socket_fd == -1) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, MAX_BUFFER_SIZE);
    int bytes_received = recv(client_socket_fd, buffer, MAX_BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print received data
    printf("Received data: %s\n", buffer);

    // Send data back to the client
    memset(buffer, 0, MAX_BUFFER_SIZE);
    snprintf(buffer, MAX_BUFFER_SIZE, "Thank you for connecting!\n");
    send(client_socket_fd, buffer, strlen(buffer), 0);

    // Close the client connection
    close(client_socket_fd);

    // Close the server socket
    close(server_socket_fd);

    return 0;
}