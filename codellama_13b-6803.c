//Code Llama-13B DATASET v1.0 Category: Networking ; Style: ultraprecise
// Networking example program
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define port number and server address
#define PORT 8080
#define SERVER_ADDR "127.0.0.1"

// Define buffer size
#define BUFFER_SIZE 1024

// Function to print error and exit
void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        error("socket");
    }

    // Set address and port number for the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr) <= 0) {
        error("inet_pton");
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("connect");
    }

    // Send a message to the server
    char buffer[BUFFER_SIZE] = "Hello, server!";
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        error("send");
    }

    // Receive a message from the server
    if (recv(sock, buffer, BUFFER_SIZE, 0) < 0) {
        error("recv");
    }

    // Print the received message
    printf("Received message: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}