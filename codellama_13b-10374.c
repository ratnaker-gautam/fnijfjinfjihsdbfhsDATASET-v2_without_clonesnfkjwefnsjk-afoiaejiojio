//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: intelligent
/*
 * Simple Web Server in C
 *
 * This program listens on port 8080 and prints the received HTTP request to stdout.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket() failed");
        return 1;
    }

    // Initialize address/port structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen() failed");
        return 1;
    }

    printf("Web server listening on port %d\n", PORT);

    while (1) {
        int client_sock;
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        // Accept an incoming connection
        client_sock = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept() failed");
            return 1;
        }

        // Receive HTTP request from client
        memset(buffer, 0, BUFFER_SIZE);
        int n = recv(client_sock, buffer, BUFFER_SIZE, 0);
        if (n < 0) {
            perror("recv() failed");
            return 1;
        }

        // Print received HTTP request to stdout
        printf("Received HTTP request: %s\n", buffer);

        // Close client socket
        close(client_sock);
    }

    // Close server socket
    close(sockfd);

    return 0;
}