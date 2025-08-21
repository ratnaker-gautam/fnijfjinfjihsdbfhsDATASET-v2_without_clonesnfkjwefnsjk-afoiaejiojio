//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: complete
// A unique C TCP/IP Programming example program in a complete style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen = sizeof(client_addr);
    char buffer[1024] = {0};

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up address of server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to a port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept incoming connections
        if ((new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("accept() failed");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        if (recv(new_fd, buffer, 1024, 0) < 0) {
            perror("recv() failed");
            exit(EXIT_FAILURE);
        }

        // Echo data back to client
        if (send(new_fd, buffer, strlen(buffer), 0) < 0) {
            perror("send() failed");
            exit(EXIT_FAILURE);
        }

        // Close connection
        close(new_fd);
    }

    return 0;
}