//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: expert-level
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    int client = accept(sock, NULL, NULL);
    if (client < 0) {
        perror("accept");
        exit(1);
    }

    // Read from the client
    char buffer[1024];
    int n = read(client, buffer, 1024);
    if (n < 0) {
        perror("read");
        exit(1);
    }

    // Send a response to the client
    char *response = "Hello, client!";
    n = write(client, response, strlen(response));
    if (n < 0) {
        perror("write");
        exit(1);
    }

    // Close the socket
    close(sock);

    return 0;
}