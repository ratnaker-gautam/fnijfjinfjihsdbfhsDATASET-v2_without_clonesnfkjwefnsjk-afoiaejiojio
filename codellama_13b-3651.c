//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: mind-bending
// Mind-bending C Socket programming example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Error listening on socket");
        return 1;
    }

    // Accept an incoming connection
    int client = accept(sock, NULL, NULL);
    if (client < 0) {
        perror("Error accepting connection");
        return 1;
    }

    // Read and print the client's message
    char buffer[256];
    int n = read(client, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Error reading from socket");
        return 1;
    }
    printf("Received message: %.*s\n", n, buffer);

    // Send a response to the client
    char response[] = "Hello, client!";
    if (write(client, response, sizeof(response)) < 0) {
        perror("Error writing to socket");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}