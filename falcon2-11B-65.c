//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    // Initialize socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error: Failed to create socket");
        exit(1);
    }

    // Bind socket to localhost and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    int bind_result = bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (bind_result < 0) {
        perror("Error: Failed to bind socket");
        exit(1);
    }

    // Listen for incoming connections
    int listen_result = listen(socket_fd, 5);
    if (listen_result < 0) {
        perror("Error: Failed to listen on socket");
        exit(1);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket_fd < 0) {
            perror("Error: Failed to accept connection");
            exit(1);
        }

        // Receive data from client
        char buffer[1024];
        int num_bytes_received = recv(client_socket_fd, buffer, sizeof(buffer), 0);
        if (num_bytes_received < 0) {
            perror("Error: Failed to receive data");
            exit(1);
        }

        // Process data and send response
        printf("Received message: %s\n", buffer);
        printf("Sending response...\n");

        // Send response back to client
        send(client_socket_fd, buffer, sizeof(buffer), 0);

        // Close client connection
        close(client_socket_fd);
    }

    close(socket_fd);
    return 0;
}