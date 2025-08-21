//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: shocked
/*
 * A simple web server in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_REQUEST_LEN 1024

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) == -1) {
        perror("Listen failed");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sock == -1) {
            perror("Accept failed");
            exit(1);
        }

        // Read the request from the client
        char request[MAX_REQUEST_LEN];
        int request_len = read(client_sock, request, MAX_REQUEST_LEN);
        if (request_len == -1) {
            perror("Read failed");
            exit(1);
        }

        // Print the request
        printf("Request: %s\n", request);

        // Send a response to the client
        char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body>Hello, World!</body></html>\r\n";
        send(client_sock, response, strlen(response), 0);

        // Close the client connection
        close(client_sock);
    }

    return 0;
}