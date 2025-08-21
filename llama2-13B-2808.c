//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define BUFFER_SIZE 1024

struct client_info {
    int sock;
    char ip_address[INET_ADDRSTRLEN];
};

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind socket to address and port
    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", server_addr.sin_port);

    // Accept incoming connections
    int client_sock = accept(server_sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Get client IP address and port number
    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = 0,
        .sin_addr.s_addr = 0
    };
    socklen_t client_addr_len = sizeof(client_addr);
    getpeername(client_sock, (struct sockaddr *)&client_addr, &client_addr_len);

    // Print client IP address and port number
    printf("Client connected from IP address %s and port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Send and receive data
    char buffer[BUFFER_SIZE];
    int bytes_sent = send(client_sock, "Hello, client!", 13, 0);
    if (bytes_sent < 0) {
        perror("Sending data failed");
        exit(EXIT_FAILURE);
    }

    int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("Receiving data failed");
        exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);

    // Close socket
    close(client_sock);

    return 0;
}