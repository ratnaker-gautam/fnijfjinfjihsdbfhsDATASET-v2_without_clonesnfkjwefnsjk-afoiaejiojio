//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define BUF_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[BUF_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port 8080\n");

    while (1) {
        // Accept incoming connection
        addrlen = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &addrlen);
        if (client_sock == -1) {
            perror("accept");
            continue;
        }

        // Send welcome message to client
        send(client_sock, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // Receive message from client
        memset(buffer, 0, BUF_SIZE);
        int bytes_received = recv(client_sock, buffer, BUF_SIZE, 0);
        if (bytes_received <= 0) {
            perror("recv");
            close(client_sock);
            continue;
        }

        // Echo message back to client
        send(client_sock, buffer, bytes_received, 0);

        // Close client socket
        close(client_sock);
    }

    close(sock);
    return 0;
}