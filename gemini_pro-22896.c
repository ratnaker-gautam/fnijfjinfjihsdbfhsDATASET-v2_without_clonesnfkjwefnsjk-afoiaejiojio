//GEMINI-pro DATASET v1.0 Category: Networking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to a port.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    int bind_result = bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));
    if (bind_result == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections.
    int listen_result = listen(sockfd, 5);
    if (listen_result == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection.
    int connfd = accept(sockfd, NULL, NULL);
    if (connfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client.
    char buffer[1024];
    int read_result = read(connfd, buffer, sizeof(buffer));
    if (read_result == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Write data to the client.
    int write_result = write(connfd, buffer, read_result);
    if (write_result == -1) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the connection.
    int close_result = close(connfd);
    if (close_result == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    // Close the socket.
    int close_result2 = close(sockfd);
    if (close_result2 == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}