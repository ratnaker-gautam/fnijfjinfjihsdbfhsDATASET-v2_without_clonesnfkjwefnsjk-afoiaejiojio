//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: retro
/*
 * C Simple Web Server
 * A retro-style web server written in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 80
#define MAX_CONNECTIONS 10

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024] = {0};

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() failed");
        return 1;
    }

    // Setup the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("listen() failed");
        return 1;
    }

    printf("Server started and listening on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *) &client_addr, &client_len)) < 0) {
            perror("accept() failed");
            return 1;
        }

        // Read data from the client
        read(client_sock, buffer, sizeof(buffer));

        // Send a response to the client
        char *response = "HTTP/1.1 200 OK\r\nContent-Length: 12\r\n\r\nHello, World!";
        send(client_sock, response, strlen(response), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}