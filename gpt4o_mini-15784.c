//GPT-4o-mini DATASET v1.0 Category: Networking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error("socket failed");
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        error("setsockopt");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the given IP and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error("bind failed");
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        error("listen");
    }

    printf("Listening on port %d...\n", PORT);

    // Accept a connection from a client
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            error("accept");
        }

        printf("Client connected: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        int bytes_read;
        while ((bytes_read = read(new_socket, buffer, BUFFER_SIZE)) > 0) {
            printf("Message received: %s\n", buffer);
            send(new_socket, buffer, bytes_read, 0);
            memset(buffer, 0, BUFFER_SIZE);  // Clear buffer to ensure it does not contain old data
        }

        if (bytes_read < 0) {
            error("read");
        } else {
            printf("Client disconnected: %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));
        }

        close(new_socket);  // Close the connection with the client
    }

    // Close the server socket
    close(server_fd);
    return 0;
}