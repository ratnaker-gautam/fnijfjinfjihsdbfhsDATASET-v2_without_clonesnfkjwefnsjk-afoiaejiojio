//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: random
// Simple Web Server Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, new_sock;
    struct sockaddr_in server, client;
    char buffer[BUF_SIZE];
    socklen_t client_len = sizeof(client);

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed.");
        exit(EXIT_FAILURE);
    }

    // Bind socket to address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed.");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listen failed.");
        exit(EXIT_FAILURE);
    }

    while (1) {
        new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (new_sock < 0) {
            perror("Accept failed.");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        memset(buffer, 0, BUF_SIZE);
        read(new_sock, buffer, BUF_SIZE);
        printf("Received data from client: %s\n", buffer);

        // Send data to client
        const char *response = "HTTP/1.1 200 OK\r\nContent-Length: 12\r\n\r\nHello, world!";
        write(new_sock, response, strlen(response));
        close(new_sock);
    }

    return 0;
}