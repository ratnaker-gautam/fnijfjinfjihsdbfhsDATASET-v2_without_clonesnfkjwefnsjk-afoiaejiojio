//Code Llama-13B DATASET v1.0 Category: Networking ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // Initialize server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        return 1;
    }

    // Accept incoming connections
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept() failed");
        return 1;
    }

    // Receive data from the client
    char buffer[1024];
    int bytes_received = recv(client_sock, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
        perror("recv() failed");
        return 1;
    }

    // Echo the received data back to the client
    int bytes_sent = send(client_sock, buffer, bytes_received, 0);
    if (bytes_sent < 0) {
        perror("send() failed");
        return 1;
    }

    // Close the connection
    close(client_sock);
    close(sock);

    return 0;
}