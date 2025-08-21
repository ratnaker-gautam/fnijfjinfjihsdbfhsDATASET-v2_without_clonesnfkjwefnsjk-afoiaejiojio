//Code Llama-13B DATASET v1.0 Category: Networking ; Style: careful
/*
 * A simple C networking example program
 *
 * This program listens on port 8080 for incoming connections,
 * and when a connection is made, it sends a message to the client.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set the address and port for the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Send a message to the client
    char message[] = "Hello, client!";
    if (send(client_sock, message, strlen(message), 0) < 0) {
        perror("send failed");
        exit(1);
    }

    // Close the socket
    close(client_sock);
    close(sock);

    return 0;
}