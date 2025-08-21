//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up address and port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept() failed");
        exit(EXIT_FAILURE);
    }

    // Receive data from client
    char buffer[256];
    int bytes_recv = recv(client_sock, buffer, sizeof(buffer), 0);
    if (bytes_recv < 0) {
        perror("recv() failed");
        exit(EXIT_FAILURE);
    }

    // Send data to client
    char response[] = "Hello, client!";
    if (send(client_sock, response, strlen(response), 0) < 0) {
        perror("send() failed");
        exit(EXIT_FAILURE);
    }

    // Close socket
    close(sock);
    close(client_sock);

    return 0;
}