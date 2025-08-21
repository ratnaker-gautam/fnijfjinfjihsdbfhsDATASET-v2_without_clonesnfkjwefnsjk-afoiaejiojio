//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, conn_fd, len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Create a server socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, 5);
    printf("Listening for incoming connections...\n");

    // Accept incoming connection
    conn_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&len);
    if (conn_fd < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to %s\n", inet_ntoa(client_addr.sin_addr));

    // Receive data
    len = recv(conn_fd, buffer, 256, 0);
    if (len < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }
    printf("Received %d bytes: %s\n", len, buffer);

    // Send data
    send(conn_fd, "Hello, client!\n", strlen("Hello, client!\n"), 0);
    printf("Sent: %s\n", "Hello, client!\n");

    // Close socket
    close(conn_fd);
    close(server_fd);

    return 0;
}