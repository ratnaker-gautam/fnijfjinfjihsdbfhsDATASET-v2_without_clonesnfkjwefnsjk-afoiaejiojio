//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char *message = "Hello, world!";
    char buffer[BUF_SIZE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Failed to create socket");
        exit(1);
    }

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        exit(1);
    }

    // Send message
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("Failed to send message");
        exit(1);
    }

    // Receive response
    if (recv(sock, buffer, BUF_SIZE, 0) < 0) {
        perror("Failed to receive response");
        exit(1);
    }

    // Print response
    printf("Response: %s\n", buffer);

    // Close socket
    close(sock);

    return 0;
}