//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    printf("Starting Server...\n");

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Initialize server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(5000);

    // Bind to port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding to port\n");
        exit(1);
    }

    // Listen for connections
    if (listen(server_socket, 5) == -1) {
        printf("Error listening for connections\n");
        exit(1);
    }

    printf("Server started on port 5000\n");

    while (1) {
        // Accept a connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Send welcome message to client
        send(client_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive data from client
        memset(buffer, 0, BUFFER_SIZE);
        while (recv(client_socket, buffer, BUFFER_SIZE, 0) > 0) {
            // Echo received data back to client
            send(client_socket, buffer, strlen(buffer), 0);
        }

        // Close client socket
        close(client_socket);
    }

    return 0;
}