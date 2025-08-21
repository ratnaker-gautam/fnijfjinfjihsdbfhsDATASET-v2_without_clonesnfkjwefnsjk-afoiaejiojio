//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: Alan Turing
// Alan Turing's Socket Programming Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        return 1;
    }

    // Fill in the address struct
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Failed to bind socket");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Failed to listen for incoming connections");
        return 1;
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("Failed to accept incoming connection");
        return 1;
    }

    // Receive data from the client
    char buf[1024];
    ssize_t bytes_received = recv(client_sock, buf, sizeof(buf), 0);
    if (bytes_received < 0) {
        perror("Failed to receive data from client");
        return 1;
    }

    // Send data to the client
    char response[] = "Hello, client!";
    if (send(client_sock, response, sizeof(response), 0) < 0) {
        perror("Failed to send data to client");
        return 1;
    }

    // Close the connection
    close(client_sock);
    close(sock);

    return 0;
}