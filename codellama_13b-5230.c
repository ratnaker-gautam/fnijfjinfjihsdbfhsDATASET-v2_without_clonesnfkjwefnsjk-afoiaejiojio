//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: excited
/*
 * Socket Programming Example
 *
 * This program creates a socket, binds it to a specific port, and listens for incoming connections.
 * When a connection is established, the program sends a message to the client and then closes the connection.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Bind the socket to a specific port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        return 1;
    }

    printf("Waiting for incoming connections...\n");

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept");
        return 1;
    }

    // Send a message to the client
    char buffer[] = "Hello, client!";
    if (send(client_sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // Close the connection
    close(client_sock);
    close(sock);

    printf("Connection closed\n");

    return 0;
}