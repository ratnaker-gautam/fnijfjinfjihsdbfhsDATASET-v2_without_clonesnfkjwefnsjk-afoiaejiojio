//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 20
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int socket_fd, client_socket_fd, addrlen, new_socket_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        fprintf(stderr, "Error creating socket\n");
        exit(1);
    }

    // Set socket options
    int opt = 1;
    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        fprintf(stderr, "Error binding socket\n");
        exit(1);
    }

    // Listen for connections
    if (listen(socket_fd, BACKLOG) == -1) {
        fprintf(stderr, "Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept connections and handle requests
    while (1) {
        // Clear buffer
        memset(buffer, 0, BUFFER_SIZE);

        // Accept connection
        addrlen = sizeof(client_addr);
        client_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (client_socket_fd == -1) {
            fprintf(stderr, "Error accepting connection\n");
            continue;
        }

        // Handle request
        while (1) {
            // Receive data from client
            int bytes_received = recv(client_socket_fd, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                fprintf(stderr, "Error receiving data\n");
                break;
            }

            // Send response to client
            send(client_socket_fd, buffer, strlen(buffer), 0);
        }

        // Close client socket
        close(client_socket_fd);
    }

    close(socket_fd);
    return 0;
}