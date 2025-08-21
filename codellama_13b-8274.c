//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: Cryptic
// A unique C Simple Web Server example program in a Cryptic style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_REQUEST_LEN 1024

int main(void) {
    // Create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the specified port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("accept");
        exit(1);
    }

    // Receive the HTTP request
    char request[MAX_REQUEST_LEN];
    int bytes_received = recv(client_fd, request, MAX_REQUEST_LEN, 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(1);
    }

    // Send the HTTP response
    char response[] = "HTTP/1.1 200 OK\r\n"
                      "Content-Type: text/html\r\n"
                      "\r\n"
                      "<html><body><h1>Hello, World!</h1></body></html>";
    int bytes_sent = send(client_fd, response, sizeof(response), 0);
    if (bytes_sent < 0) {
        perror("send");
        exit(1);
    }

    // Close the connection
    close(client_fd);
    close(server_fd);

    return 0;
}