//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: surprised
/*
 * C Client Server Application Example
 *
 * This program demonstrates a basic client-server application in C.
 * The client sends a message to the server, which then echoes the message back to the client.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[MAX_BUFFER];
    socklen_t client_len = sizeof(client);

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive the message from the client
    if (recv(client_sock, buffer, MAX_BUFFER, 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Echo the message back to the client
    if (send(client_sock, buffer, strlen(buffer), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sock);

    return 0;
}