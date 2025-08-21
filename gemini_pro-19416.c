//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Curious Case of the Elusive Socket

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sock, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Peek at the message from the client
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int n = recv(client_sock, buffer, sizeof(buffer), MSG_PEEK);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the message to the console
    printf("Peeked message: %s", buffer);

    // Close the connection
    close(client_sock);
    close(sock);

    return EXIT_SUCCESS;
}