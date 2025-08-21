//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: single-threaded
/*
 * TCP/IP Programming Example Program
 * Single-threaded style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR: Could not create socket");
        return 1;
    }

    // Set address information
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind address to socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR: Could not bind socket");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("ERROR: Could not listen for incoming connections");
        return 1;
    }

    // Accept incoming connections
    clilen = sizeof(cli_addr);
    new_fd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (new_fd < 0) {
        perror("ERROR: Could not accept incoming connection");
        return 1;
    }

    // Receive data from client
    while (1) {
        int n = recv(new_fd, buffer, 256, 0);
        if (n < 0) {
            perror("ERROR: Could not receive data from client");
            return 1;
        }
        if (n == 0) {
            break;
        }

        // Send data to client
        int m = send(new_fd, buffer, n, 0);
        if (m < 0) {
            perror("ERROR: Could not send data to client");
            return 1;
        }
    }

    // Close socket
    close(new_fd);
    close(sockfd);

    return 0;
}