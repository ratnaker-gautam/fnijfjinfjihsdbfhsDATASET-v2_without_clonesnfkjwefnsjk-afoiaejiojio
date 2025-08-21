//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: lively
/*
 * A simple web server example program in a lively style.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Bind socket to port
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen on socket
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        struct sockaddr_in client;
        socklen_t client_len = sizeof(client);
        int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read request from client
        char request[256];
        int request_len = read(client_sock, request, sizeof(request));
        if (request_len < 0) {
            perror("read failed");
            exit(1);
        }
        printf("Request received: %s\n", request);

        // Send response to client
        char response[] = "Hello, world!";
        int response_len = strlen(response);
        if (write(client_sock, response, response_len) < 0) {
            perror("write failed");
            exit(1);
        }

        // Close client socket
        close(client_sock);
    }

    return 0;
}