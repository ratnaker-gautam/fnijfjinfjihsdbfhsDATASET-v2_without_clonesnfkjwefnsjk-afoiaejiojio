//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main() {
    int sock, client_sock, client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // Create a TCP socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(1);
    }

    // Accept incoming connections
    client_len = sizeof(client_addr);
    if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        perror("accept() failed");
        exit(1);
    }

    // Receive and print the message
    if (recv(client_sock, buffer, 256, 0) < 0) {
        perror("recv() failed");
        exit(1);
    }
    printf("Received message: %s\n", buffer);

    // Send a response message
    if (send(client_sock, "Hello, client!", 13, 0) < 0) {
        perror("send() failed");
        exit(1);
    }

    // Close the socket
    close(client_sock);

    return 0;
}