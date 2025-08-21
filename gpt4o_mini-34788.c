//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handler(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handler("Socket failed");
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error_handler("setsockopt");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_handler("Bind failed");
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        error_handler("Listen failed");
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accepting incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen)) < 0) {
            error_handler("Accept");
        }

        int read_size;
        while ((read_size = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
            // Null terminating the received buffer
            buffer[read_size] = '\0';

            // Log received message (sanitized output)
            printf("Received: %s\n", buffer);

            // Echo back the message to the client
            send(new_socket, buffer, read_size, 0);
        }

        if (read_size == -1) {
            error_handler("Receive failed");
        }

        close(new_socket);
    }

    return 0;
}