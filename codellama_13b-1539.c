//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: portable
/*
 * Example Socket Program
 *
 * Author:
 * Date:
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_LINE 256

int main(int argc, char *argv[]) {
    int sock, conn;
    struct sockaddr_in server, client;
    char buffer[MAX_LINE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // Bind address to socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    conn = accept(sock, (struct sockaddr *)&client, (socklen_t *)&client);
    if (conn < 0) {
        perror("accept");
        exit(1);
    }

    // Receive data from client
    int n = read(conn, buffer, MAX_LINE);
    if (n < 0) {
        perror("read");
        exit(1);
    }

    // Print received data
    printf("Received: %s\n", buffer);

    // Close connection
    close(conn);

    return 0;
}