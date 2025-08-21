//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: automated
/*
 * A simple TCP/IP client and server program in C
 *
 * Usage:
 *     Server: ./server <port>
 *     Client: ./client <host> <port>
 *
 * Example:
 *     Server: ./server 8080
 *     Client: ./client localhost 8080
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    char buf[BUF_SIZE];
    int bytes_read;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Initialize server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    listen(sock, 3);

    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client, sizeof(client));
    if (conn_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Receive data from the client
    while ((bytes_read = recv(conn_sock, buf, BUF_SIZE, 0)) > 0) {
        printf("Received: %s\n", buf);
    }

    // Close the socket
    close(conn_sock);

    return 0;
}