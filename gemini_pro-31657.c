//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address and port
    struct sockaddr_in addr;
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
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    int client_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (client_sock < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client
    char buffer[256];
    int bytes_read = recv(client_sock, buffer, sizeof(buffer), 0);
    if (bytes_read < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Process the data
    printf("Received: %s\n", buffer);

    // Write data to the client
    char *message = "Hello, world!\n";
    int bytes_written = send(client_sock, message, strlen(message), 0);
    if (bytes_written < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return EXIT_SUCCESS;
}