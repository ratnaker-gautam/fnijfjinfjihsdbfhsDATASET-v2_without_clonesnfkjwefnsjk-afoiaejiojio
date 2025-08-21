//Code Llama-13B DATASET v1.0 Category: Simple HTTP Proxy ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sock, client_sock, port;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    char buffer[1024];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind to address
    if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 10) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connection
    addr_len = sizeof(client_addr);
    client_sock = accept(sock, (struct sockaddr *) &client_addr, &addr_len);
    if (client_sock < 0) {
        perror("accept");
        exit(1);
    }

    // Read from client
    memset(buffer, 0, 1024);
    if (read(client_sock, buffer, 1024) < 0) {
        perror("read");
        exit(1);
    }

    // Write to server
    if (write(client_sock, buffer, 1024) < 0) {
        perror("write");
        exit(1);
    }

    // Close connection
    close(client_sock);
    close(sock);

    return 0;
}