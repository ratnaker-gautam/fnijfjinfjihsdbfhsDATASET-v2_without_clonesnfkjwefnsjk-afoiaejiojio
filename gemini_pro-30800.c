//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

int main() {
    // Create a socket
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        perror("socket() error");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(12345);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind() error");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_sock, 5) == -1) {
        perror("listen() error");
        exit(1);
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock == -1) {
        perror("accept() error");
        exit(1);
    }

    // Receive data from the client
    char buf[BUF_SIZE];
    int recv_len;
    while ((recv_len = recv(client_sock, buf, BUF_SIZE, 0)) > 0) {
        // Process the received data
        printf("Received data: %s\n", buf);

        // Send data back to the client
        if (send(client_sock, buf, recv_len, 0) == -1) {
            perror("send() error");
            exit(1);
        }
    }

    if (recv_len == -1) {
        perror("recv() error");
        exit(1);
    }

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(server_sock);

    return 0;
}