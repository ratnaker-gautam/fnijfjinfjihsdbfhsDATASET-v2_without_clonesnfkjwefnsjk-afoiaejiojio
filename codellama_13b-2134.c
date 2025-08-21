//Code Llama-13B DATASET v1.0 Category: Networking ; Style: beginner-friendly
/*
 * A simple network server that listens on port 8080 and
 * sends a message back to the client when it connects.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(int argc, char **argv) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Setup the server address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Listen on the socket for incoming connections
    if (listen(sock, 1) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept() failed");
        exit(EXIT_FAILURE);
    }

    // Send a message to the client
    char message[] = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Close the socket
    close(client_sock);

    return EXIT_SUCCESS;
}