//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void handle_client(int client_sockfd) {
    char buffer[BUFFER_SIZE];
    int n;

    // Read request from client
    memset(buffer, 0, BUFFER_SIZE);
    n = read(client_sockfd, buffer, BUFFER_SIZE - 1);
    if (n < 0) error("Error reading from socket");

    // Extract host and port from request
    char *host_start = strstr(buffer, "Host: ") + 6;
    char *host_end = strchr(host_start, '\r');
    *host_end = '\0';

    // Create a new socket to the requested host
    int server_sockfd;
    struct sockaddr_in server_addr;

    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd < 0) error("Error opening socket");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, host_start, &server_addr.sin_addr);

    if (connect(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Forward request to the server
    write(server_sockfd, buffer, n);

    // Read response from server and send it back to client
    while ((n = read(server_sockfd, buffer, BUFFER_SIZE)) > 0) {
        write(client_sockfd, buffer, n);
    }

    // Close sockets
    close(server_sockfd);
    close(client_sockfd);
}

int main() {
    int sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("Error opening socket");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error on binding");
    }

    listen(sockfd, 5);

    printf("HTTP Proxy Server listening on port %d...\n", PORT);

    while (1) {
        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
        if (client_sockfd < 0) error("Error on accept");

        if (fork() == 0) {
            close(sockfd);  // Close the original socket in the child process
            handle_client(client_sockfd);
            exit(0);
        }
        close(client_sockfd);  // Parent process closes client socket
    }

    close(sockfd);
    return 0;
}