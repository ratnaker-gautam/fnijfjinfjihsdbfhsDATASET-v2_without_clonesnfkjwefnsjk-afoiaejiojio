//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: complete
/*
 * socket_example.c
 *
 * A simple example of socket programming in C
 *
 */

#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sock, client_sock, client_len, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket failed");
        exit(1);
    }

    // Setup the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen on the socket
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept a connection
    client_len = sizeof(client_addr);
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Receive a message from the client
    n = recv(client_sock, buffer, BUFFER_SIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }

    // Print the received message
    printf("Received: %s\n", buffer);

    // Send a message to the client
    n = send(client_sock, "Hello, client!", 13, 0);
    if (n < 0) {
        perror("send failed");
        exit(1);
    }

    // Close the socket
    close(sock);
    return 0;
}