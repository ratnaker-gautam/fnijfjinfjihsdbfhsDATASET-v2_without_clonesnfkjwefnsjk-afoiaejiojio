//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: distributed
/*
 * Distributed Socket Programming Example
 *
 * This program demonstrates a simple client-server communication using sockets in a distributed style.
 * The client sends a message to the server, which then sends a response back to the client.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number
#define PORT 8080

// Define the message size
#define MSG_SIZE 1024

// Define the server address
#define SERVER_ADDR "127.0.0.1"

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // Define the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 1;
    }

    // Send a message to the server
    char message[MSG_SIZE];
    printf("Enter a message: ");
    fgets(message, MSG_SIZE, stdin);
    if (send(sock, message, strlen(message), 0) < 0) {
        perror("send() failed");
        return 1;
    }

    // Receive a response from the server
    char response[MSG_SIZE];
    if (recv(sock, response, MSG_SIZE, 0) < 0) {
        perror("recv() failed");
        return 1;
    }

    // Print the response
    printf("Response from the server: %s\n", response);

    // Close the socket
    close(sock);

    return 0;
}