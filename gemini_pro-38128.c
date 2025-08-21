//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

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
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sock, 10) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client
    char buffer[1024];
    ssize_t bytes_read;
    do {
        bytes_read = read(client_sock, buffer, sizeof(buffer));
        if (bytes_read < 0) {
            perror("read");
            return EXIT_FAILURE;
        }

        // Process the data
        printf("Received %ld bytes: %s", bytes_read, buffer);

        // Write data back to the client
        if (write(client_sock, buffer, bytes_read) < 0) {
            perror("write");
            return EXIT_FAILURE;
        }
    } while (bytes_read > 0);

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return EXIT_SUCCESS;
}