//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: all-encompassing
/*
 * C Simple Web Server Example
 *
 * This program creates a simple web server that listens on port 8080
 * and responds to HTTP requests with a "Hello, World!" message.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    int client_sock;
    char buffer[BUF_SIZE];
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        client_len = sizeof(client_addr);
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }

        // Read the request from the client
        memset(buffer, 0, BUF_SIZE);
        if (recv(client_sock, buffer, BUF_SIZE, 0) < 0) {
            perror("recv");
            exit(1);
        }

        // Send the response to the client
        char *response = "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 13\r\n"
            "\r\n"
            "Hello, World!\r\n";
        if (send(client_sock, response, strlen(response), 0) < 0) {
            perror("send");
            exit(1);
        }

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}