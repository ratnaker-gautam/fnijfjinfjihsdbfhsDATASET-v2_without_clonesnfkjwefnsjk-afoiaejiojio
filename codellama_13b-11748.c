//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: invasive
/*
 * Unique C Socket Programming Example
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, conn;
    struct sockaddr_in server, client;
    char buf[BUF_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set server address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the server address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    conn = accept(sock, (struct sockaddr *)NULL, NULL);
    if (conn < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive incoming data
    recv(conn, buf, BUF_SIZE, 0);

    // Print the received data
    printf("Received: %s\n", buf);

    // Close the socket
    close(sock);

    return 0;
}