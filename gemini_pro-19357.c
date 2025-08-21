//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

struct sockaddr_in server_addr, client_addr;
int server_fd, client_fd, len;
char buffer[256];

int main(int argc, char *argv[]) {
    // Create a socket.
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address.
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address.
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections.
    if (listen(server_fd, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection.
    len = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &len);
    if (client_fd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read data from the client.
    while (1) {
        if (recv(client_fd, buffer, sizeof(buffer), 0) <= 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        // Write data to the client.
        if (send(client_fd, buffer, strlen(buffer), 0) <= 0) {
            perror("send");
            exit(EXIT_FAILURE);
        }
    }

    // Close server socket.
    close(server_fd);
    // Close client socket.
    close(client_fd);
    return EXIT_SUCCESS;
}