//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: surprised
// Socket Programming Example
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    // Set up address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        return 1;
    }

    printf("Server listening on port %d\n", 8080);

    // Accept incoming connections
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        return 1;
    }

    printf("Client connected\n");

    // Read and write data
    char buffer[256];
    int n = read(client_sock, buffer, 256);
    if (n < 0) {
        perror("read failed");
        return 1;
    }

    printf("Received %d bytes\n", n);
    n = write(client_sock, buffer, n);
    if (n < 0) {
        perror("write failed");
        return 1;
    }

    printf("Sent %d bytes\n", n);

    // Close the socket
    close(client_sock);
    close(sock);

    return 0;
}