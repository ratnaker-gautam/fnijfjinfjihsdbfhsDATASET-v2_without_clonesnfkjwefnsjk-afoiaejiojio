//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: active
/*
 * Example C Socket Program
 *
 * This program creates a TCP server and waits for incoming connections.
 * When a connection is established, it sends a message to the client and closes the connection.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        return 1;
    }

    // Bind the socket to a port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        return 1;
    }

    // Accept incoming connections
    struct sockaddr_in client;
    socklen_t client_len = sizeof(client);
    int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        return 1;
    }

    // Send a message to the client
    char buffer[] = "Hello, client!";
    if (send(client_sock, buffer, strlen(buffer), 0) < 0) {
        perror("send failed");
        return 1;
    }

    // Close the socket
    close(client_sock);
    close(sock);

    return 0;
}