//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 1024
#define BACKLOG 10

int main(int argc, char **argv) {
    int listen_socket, client_socket, bytes_received;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_LINE];

    // Create socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("socket");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "0.0.0.0", &server_addr.sin_addr);

    // Bind socket
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen on socket
    if (listen(listen_socket, BACKLOG) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept client connection
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Receive request from client
        bytes_received = recv(client_socket, buffer, MAX_LINE, 0);
        if (bytes_received <= 0) {
            perror("recv");
            close(client_socket);
            continue;
        }

        // Forward request to server
        send(client_socket, buffer, bytes_received, 0);

        // Receive response from server
        bytes_received = recv(client_socket, buffer, MAX_LINE, 0);
        if (bytes_received <= 0) {
            perror("recv");
            close(client_socket);
            continue;
        }

        // Forward response to client
        send(listen_socket, buffer, bytes_received, 0);

        // Close connections
        close(client_socket);
    }

    return 0;
}