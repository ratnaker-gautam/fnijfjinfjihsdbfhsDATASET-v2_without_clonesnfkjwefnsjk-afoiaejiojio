//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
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
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Receive data from the client
    char buf[1024];
    int n = recv(client_sock, buf, sizeof(buf), 0);
    if (n < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send data to the client
    n = send(client_sock, buf, n, 0);
    if (n < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return EXIT_SUCCESS;
}