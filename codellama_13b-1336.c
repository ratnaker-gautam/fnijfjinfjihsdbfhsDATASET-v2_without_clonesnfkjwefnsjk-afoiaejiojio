//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: immersive
/*
 * C Socket Programming Example
 *
 * This program demonstrates a simple client-server communication using
 * sockets in C. The client sends a string to the server, which then
 * responds with a string.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(1);
    }

    // Send a string to the server
    char buf[MAX_BUF_SIZE] = "Hello, Server!";
    if (send(sock, buf, strlen(buf), 0) < 0) {
        perror("send() failed");
        exit(1);
    }

    // Receive the response from the server
    memset(buf, 0, MAX_BUF_SIZE);
    if (recv(sock, buf, MAX_BUF_SIZE, 0) < 0) {
        perror("recv() failed");
        exit(1);
    }

    printf("Received response from server: %s\n", buf);

    // Close the socket
    close(sock);

    return 0;
}