//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: synchronous
/*
 * A simple chat server using synchronous I/O
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 5000
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read from the client
    if (read(client_fd, buffer, 1024) < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    // Print the received message
    printf("Client message: %s", buffer);

    // Send a response back to the client
    if (write(client_fd, "Hello, client!", 13) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Close the connection
    close(client_fd);

    return 0;
}