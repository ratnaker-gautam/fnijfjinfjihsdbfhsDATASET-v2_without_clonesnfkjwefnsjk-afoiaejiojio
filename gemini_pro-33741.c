//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to handle client requests
void handle_client(int client_sock) {
    char recv_buffer[1024];
    char send_buffer[1024];
    int recv_bytes, send_bytes;

    // Receive data from client
    recv_bytes = recv(client_sock, recv_buffer, sizeof(recv_buffer), 0);
    if (recv_bytes < 0) {
        perror("Error receiving data from client");
        close(client_sock);
        return;
    }

    // Process data received from client
    printf("Received data: %s", recv_buffer);
    send_bytes = send(client_sock, "Hello world!", strlen("Hello world!"), 0);
    if (send_bytes < 0) {
        perror("Error sending data to client");
        close(client_sock);
        return;
    }

    // Close client socket
    close(client_sock);
}

int main() {
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    int port = 8080;

    // Create server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set server address and port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    // Bind server socket to address and port
    if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket to address");
        exit(EXIT_FAILURE);
    }

    // Listen for client connections
    if (listen(server_sock, 5) < 0) {
        perror("Error listening for client connections");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", port);

    // Accept client connections in a loop
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_sock < 0) {
            perror("Error accepting client connection");
            continue;
        }

        // Create a thread to handle the client request
        handle_client(client_sock);
    }

    // Close server socket
    close(server_sock);

    return 0;
}