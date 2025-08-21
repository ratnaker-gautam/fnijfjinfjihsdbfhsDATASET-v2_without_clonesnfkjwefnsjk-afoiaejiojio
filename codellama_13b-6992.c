//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: ultraprecise
/*
 * Simple Web Server Example Program
 *
 * This program creates a simple web server that listens on a specific port
 * and sends a response to any incoming request.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    char buf[BUF_SIZE];

    /* Create the socket */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    /* Initialize the server address struct */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    /* Bind the socket to the server address */
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sock, 3) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    /* Accept incoming connections */
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    /* Read the request from the client */
    if (read(client_sock, buf, BUF_SIZE) < 0) {
        perror("Error reading from client");
        exit(1);
    }

    /* Send the response to the client */
    if (write(client_sock, "HTTP/1.0 200 OK\r\n\r\n<html><body>Hello, World!</body></html>", strlen("HTTP/1.0 200 OK\r\n\r\n<html><body>Hello, World!</body></html>")) < 0) {
        perror("Error writing to client");
        exit(1);
    }

    /* Close the socket */
    close(client_sock);
    close(sock);

    return 0;
}