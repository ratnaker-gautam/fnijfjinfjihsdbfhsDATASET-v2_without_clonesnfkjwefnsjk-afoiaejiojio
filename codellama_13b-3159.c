//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: standalone
// A standalone TCP/IP programming example program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Setup the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) {
        perror("accept() failed");
        exit(EXIT_FAILURE);
    }

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read data from the client
    char buf[1024];
    ssize_t bytes_read = read(client_sock, buf, sizeof(buf));
    if (bytes_read < 0) {
        perror("read() failed");
        exit(EXIT_FAILURE);
    }

    printf("Client sent: %s\n", buf);

    // Send a response back to the client
    const char *response = "Hello, client!";
    ssize_t bytes_written = write(client_sock, response, strlen(response));
    if (bytes_written < 0) {
        perror("write() failed");
        exit(EXIT_FAILURE);
    }

    printf("Server sent: %s\n", response);

    // Close the socket
    close(client_sock);

    return 0;
}