//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

// Structure to store information about a client
typedef struct {
    int socket_fd;
    struct sockaddr_in client_addr;
    socklen_t client_len;
} client_info;

// Function to handle a client request
void handle_client(client_info *client) {
    // Read request from client
    char request[1024];
    read(client->socket_fd, request, 1024);

    // Print request
    printf("Received request: %s\n", request);

    // Send response to client
    char response[1024];
    sprintf(response, "Hello, client! You sent me: %s", request);
    write(client->socket_fd, response, strlen(response));

    // Close socket
    close(client->socket_fd);
}

// Main function
int main(int argc, char *argv[]) {
    // Create socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set address and port for server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address and port
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(socket_fd, 10) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_info client;
        client.socket_fd = accept(socket_fd, (struct sockaddr *)&client.client_addr, &client.client_len);
        if (client.socket_fd == -1) {
            perror("accept");
            continue;
        }

        // Handle client request
        handle_client(&client);
    }

    // Close socket
    close(socket_fd);

    return 0;
}