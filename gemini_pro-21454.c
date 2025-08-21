//GEMINI-pro DATASET v1.0 Category: Networking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_CLIENTS 10
#define MAX_MSG_SIZE 1024

int main() {
    int server_fd, new_socket_fd, portno;
    socklen_t clilen;
    char buffer[MAX_MSG_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    // Create a TCP socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set socket options
    int optval = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("Error setting socket options");
        exit(1);
    }

    // Bind the socket to the port
    portno = 5000;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    if (bind(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket to port");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        new_socket_fd = accept(server_fd, (struct sockaddr *) &cli_addr, &clilen);
        if (new_socket_fd < 0) {
            perror("Error accepting incoming connection");
            continue;
        }

        // Read from the client
        memset(buffer, 0, MAX_MSG_SIZE);
        int n = read(new_socket_fd, buffer, MAX_MSG_SIZE);
        if (n < 0) {
            perror("Error reading from client");
            close(new_socket_fd);
            continue;
        }

        // Write to the client
        n = write(new_socket_fd, buffer, n);
        if (n < 0) {
            perror("Error writing to client");
            close(new_socket_fd);
            continue;
        }

        // Close the client connection
        close(new_socket_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}