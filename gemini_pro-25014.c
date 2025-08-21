//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket.
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(12345);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections.
    if (listen(sock, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection.
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client.
    char buffer[1024];
    ssize_t bytes_read = recv(client_sock, buffer, sizeof(buffer), 0);
    if (bytes_read == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Write data to the client.
    ssize_t bytes_written = send(client_sock, "Hello, world!\n", 13, 0);
    if (bytes_written == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the client socket.
    if (close(client_sock) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    // Close the server socket.
    if (close(sock) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}