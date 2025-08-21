//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFFER_SIZE 1024

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address.
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    // Connect to the server.
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send a request to the server.
    char request[] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
    if (send(sockfd, request, strlen(request), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive the response from the server.
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Parse the response from the server.
    char *status_line = strtok(buffer, "\r\n");
    if (status_line == NULL) {
        perror("strtok");
        exit(EXIT_FAILURE);
    }

    // Check if the server responded with a 200 OK status code.
    if (strncmp(status_line, "HTTP/1.1 200 OK", strlen("HTTP/1.1 200 OK")) != 0) {
        fprintf(stderr, "The server did not respond with a 200 OK status code.\n");
        exit(EXIT_FAILURE);
    }

    // Print the response from the server.
    printf("%s\n", buffer);

    // Close the socket.
    if (close(sockfd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }

    return 0;
}