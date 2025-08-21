//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the socket address
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    // Accept an incoming connection
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);
    int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Read data from the client
    char buffer[1024];
    int bytes_read = recv(client_sock, buffer, 1024, 0);
    if (bytes_read < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    // Write data to the client
    char *message = "Hello, client!";
    int bytes_written = send(client_sock, message, strlen(message), 0);
    if (bytes_written < 0) {
        perror("Error writing to socket");
        exit(1);
    }

    // Close the socket
    close(client_sock);
    close(sock);

    return 0;
}