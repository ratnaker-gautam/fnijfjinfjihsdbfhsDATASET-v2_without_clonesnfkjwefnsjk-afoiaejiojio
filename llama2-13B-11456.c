//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234); // Replace with the target port
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Start the port scan
    for (int port = 1; port <= PORT_RANGE; port++) {
        // Create a socket option structure
        struct sockaddr_in client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(port);
        inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

        // Bind the client socket
        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket() failed");
            exit(EXIT_FAILURE);
        }
        bind(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr));

        // Listen for incoming connections
        if (listen(client_sock, 1) < 0) {
            perror("listen() failed");
            exit(EXIT_FAILURE);
        }

        // Accept an incoming connection
        int conn_sock = accept(client_sock, NULL, NULL);
        if (conn_sock < 0) {
            perror("accept() failed");
            exit(EXIT_FAILURE);
        }

        // Close the client socket
        close(conn_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}