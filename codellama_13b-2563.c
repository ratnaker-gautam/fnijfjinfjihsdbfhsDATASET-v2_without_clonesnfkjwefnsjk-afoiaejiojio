//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int sock, new_sock, bytes_read, client_count = 0;
    char buffer[1024];
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    // Setup server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    while (1) {
        new_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (new_sock == -1) {
            perror("accept");
            continue;
        }

        // Handle client connection
        bytes_read = read(new_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("read");
            continue;
        }

        // Print received message
        printf("Received message from client: %s\n", buffer);

        // Send response to client
        bytes_read = write(new_sock, "Hello, client!", 13);
        if (bytes_read < 0) {
            perror("write");
            continue;
        }

        // Close client connection
        close(new_sock);
        client_count++;
    }

    // Close server socket
    close(sock);

    return 0;
}