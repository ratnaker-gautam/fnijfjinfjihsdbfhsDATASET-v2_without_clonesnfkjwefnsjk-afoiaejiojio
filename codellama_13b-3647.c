//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: dynamic
// A simple TCP server that listens for incoming connections on port 1234 and sends a response to the client.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Create a TCP socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to port 1234
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd == -1) {
        perror("accept");
        exit(1);
    }

    // Receive data from the client
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, MAX_BUFFER_SIZE);
    int n = recv(client_fd, buffer, MAX_BUFFER_SIZE, 0);
    if (n == -1) {
        perror("recv");
        exit(1);
    }

    // Send a response to the client
    char response[] = "Hello, client!";
    n = send(client_fd, response, strlen(response), 0);
    if (n == -1) {
        perror("send");
        exit(1);
    }

    // Close the socket
    close(client_fd);
    close(server_fd);

    return 0;
}