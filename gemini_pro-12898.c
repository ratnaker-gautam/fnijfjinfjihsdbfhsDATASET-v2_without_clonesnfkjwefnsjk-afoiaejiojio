//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define MAX_CONNECTIONS 10

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[4096];
    int addrlen;

    // Create a server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections and handle them in a loop
    while (1) {
        addrlen = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (client_fd < 0) {
            perror("accept");
            continue; // continue to accept more incoming connections
        }

        // Read the request from the client
        memset(buffer, 0, sizeof(buffer));
        if (read(client_fd, buffer, sizeof(buffer)) < 0) {
            perror("read");
            close(client_fd); // close the client socket
            continue; // continue to accept more incoming connections
        }

        // Parse the request
        char *method, *path, *version;
        method = strtok(buffer, " ");
        path = strtok(NULL, " ");
        version = strtok(NULL, "\r\n");

        // Send a response to the client
        char *response = "HTTP/1.1 200 OK\r\n\r\nHello world!";
        if (write(client_fd, response, strlen(response)) < 0) {
            perror("write");
            close(client_fd); // close the client socket
            continue; // continue to accept more incoming connections
        }

        // Close the client socket
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return EXIT_SUCCESS;
}