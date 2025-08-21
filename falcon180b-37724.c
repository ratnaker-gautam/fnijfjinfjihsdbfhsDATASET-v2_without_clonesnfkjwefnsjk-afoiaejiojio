//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10

int main() {
    int server_socket;
    struct sockaddr_in server_addr;
    int new_socket;
    int addrlen;
    char buffer[1024];
    int bytes_received;

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for connections
    if (listen(server_socket, BACKLOG) == -1) {
        printf("Error listening\n");
        exit(1);
    }

    while (1) {
        // Accept a new connection
        new_socket = accept(server_socket, (struct sockaddr *)&server_addr, (socklen_t*)&addrlen);
        if (new_socket == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Receive data from client
        bytes_received = recv(new_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        // Send data back to client
        send(new_socket, buffer, bytes_received, 0);

        // Close connection
        close(new_socket);
    }

    return 0;
}