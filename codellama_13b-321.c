//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: Alan Turing
/*
 * Chat Server
 * A simple chat server program written in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUF_SIZE];
    char msg[BUF_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    // Bind socket to address
    if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Chat server started on port 8080\n");

    while (1) {
        // Accept incoming connection
        client_sock = accept(sock, (struct sockaddr *) &client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }

        // Receive message from client
        if (recv(client_sock, buffer, BUF_SIZE, 0) < 0) {
            perror("recv");
            exit(1);
        }

        // Echo message back to client
        if (send(client_sock, buffer, strlen(buffer), 0) < 0) {
            perror("send");
            exit(1);
        }

        // Close client socket
        close(client_sock);
    }

    // Close server socket
    close(sock);

    return 0;
}