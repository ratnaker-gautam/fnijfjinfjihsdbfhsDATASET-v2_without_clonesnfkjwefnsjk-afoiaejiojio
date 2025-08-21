//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: safe
// A safe TCP/IP programming example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define MAX_CLIENTS 10

int main() {
    // Create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Set socket options failed");
        return 1;
    }

    // Bind the socket to a port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        return 1;
    }

    // Listen to the socket
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        return 1;
    }

    // Accept connections from clients
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("Accept failed");
        return 1;
    }

    // Receive data from the client
    char buf[BUF_SIZE];
    int bytes_received = recv(client_fd, buf, BUF_SIZE, 0);
    if (bytes_received < 0) {
        perror("Receive failed");
        return 1;
    }

    // Send data to the client
    char msg[] = "Hello, client!";
    int bytes_sent = send(client_fd, msg, sizeof(msg), 0);
    if (bytes_sent < 0) {
        perror("Send failed");
        return 1;
    }

    // Close the socket
    close(client_fd);
    close(server_fd);

    return 0;
}