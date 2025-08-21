//GEMINI-pro DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Could not create socket");
        return 1;
    }

    // Bind the socket to an address and port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("Could not bind socket");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("Could not listen for connections");
        return 1;
    }

    // Accept an incoming connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Could not accept connection");
        return 1;
    }

    // Print a welcome message to the client
    const char *msg = "Welcome to my server!\n";
    send(client_sock, msg, strlen(msg), 0);

    // Receive data from the client
    char buf[1024];
    recv(client_sock, buf, sizeof(buf), 0);

    // Print the data received from the client
    printf("Client sent: %s\n", buf);

    // Close the client socket
    close(client_sock);

    // Close the server socket
    close(sock);

    return 0;
}