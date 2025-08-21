//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];
    int n;

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Set socket address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen on socket
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept connection
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("accept");
        exit(1);
    }

    // Read from client
    n = read(client_fd, buffer, 255);
    if (n < 0) {
        perror("read");
        exit(1);
    }
    buffer[n] = '\0';

    // Print message
    printf("Message from client: %s\n", buffer);

    // Send response
    n = write(client_fd, "Hello, client!", 13);
    if (n < 0) {
        perror("write");
        exit(1);
    }

    // Close connection
    close(client_fd);
    close(server_fd);

    return 0;
}