//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    // Create a socket
    int socket_fd;
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Failed to create socket\n");
        return 1;
    }

    // Bind the socket to a port
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    if (bind(socket_fd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        printf("Failed to bind socket to port\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(socket_fd, 5) < 0) {
        printf("Failed to listen on socket\n");
        return 1;
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        struct sockaddr_in client;
        socklen_t client_len = sizeof(client);
        int client_fd = accept(socket_fd, (struct sockaddr*)&client, &client_len);
        if (client_fd < 0) {
            printf("Failed to accept connection\n");
            return 1;
        }

        // Receive data from client
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        ssize_t bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
        if (bytes_read < 0) {
            printf("Failed to receive data from client\n");
            return 1;
        }

        // Echo back the received data
        ssize_t bytes_written = send(client_fd, buffer, bytes_read, 0);
        if (bytes_written < 0) {
            printf("Failed to send data to client\n");
            return 1;
        }

        // Close the connection
        close(client_fd);
    }

    return 0;
}