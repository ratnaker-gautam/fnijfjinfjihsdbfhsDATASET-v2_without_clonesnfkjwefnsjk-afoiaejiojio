//GEMINI-pro DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept a connection
    int clientfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    while ((clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) >= 0) {
        // Handle the connection
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        if (read(clientfd, buffer, sizeof(buffer)) < 0) {
            perror("read");
            close(clientfd);
            continue;
        }

        printf("Received message: %s\n", buffer);

        // Send a response
        const char *response = "HTTP/1.1 200 OK\r\n\r\nHello, world!\n";
        if (write(clientfd, response, strlen(response)) < 0) {
            perror("write");
            close(clientfd);
            continue;
        }

        // Close the connection
        close(clientfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}