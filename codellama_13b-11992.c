//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: authentic
// Socket programming example in C
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock, conn, bytes_read;
    char buffer[1024] = {0};
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    // Set address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8000);

    // Bind address to socket
    if (bind(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    conn = accept(sock, (struct sockaddr*)&client, &client_len);
    if (conn < 0) {
        perror("accept");
        exit(1);
    }

    // Receive data from client
    bytes_read = recv(conn, buffer, 1024, 0);
    if (bytes_read < 0) {
        perror("recv");
        exit(1);
    }

    // Echo received data
    printf("Received: %s\n", buffer);
    if (send(conn, buffer, bytes_read, 0) < 0) {
        perror("send");
        exit(1);
    }

    // Close connection
    close(conn);
    close(sock);

    return 0;
}