//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: expert-level
/*
 * TCP/IP Programming Example
 *
 * This program demonstrates a simple client-server application using TCP/IP sockets
 * in C. The client sends a message to the server, which then responds with a
 * message of its own.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Initialize the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send a message to the server
    char message[] = "Hello, world!";
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("send");
        exit(1);
    }

    // Receive a message from the server
    char buffer[MAX_BUF_SIZE];
    int bytes_received = recv(sock, buffer, MAX_BUF_SIZE, 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(1);
    }

    // Print the message received from the server
    printf("Message from server: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}