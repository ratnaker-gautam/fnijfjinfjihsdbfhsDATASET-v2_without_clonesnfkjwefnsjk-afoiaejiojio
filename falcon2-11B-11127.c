//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to handle client connections
void handle_connection(int client_socket) {
    // Get request from client
    char request[1024];
    int bytes_received = recv(client_socket, request, 1024, 0);
    if (bytes_received <= 0) {
        printf("Client disconnected\n");
        return;
    }

    // Process request
    printf("Received request: %s\n", request);

    // Send response
    char response[1024];
    sprintf(response, "HTTP/1.1 200 OK\r\n\r\nHello, World!");
    int bytes_sent = send(client_socket, response, strlen(response), 0);
    if (bytes_sent <= 0) {
        printf("Error sending response\n");
    }
    close(client_socket);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set up socket options
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(80);
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &address, sizeof(address));

    // Bind socket to port 80
    if (bind(server_socket, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(server_socket, 5);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Handle client connection
        handle_connection(client_socket);
    }

    close(server_socket);
    return 0;
}