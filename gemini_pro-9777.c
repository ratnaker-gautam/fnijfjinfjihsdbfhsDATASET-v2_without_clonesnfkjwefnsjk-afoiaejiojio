//GEMINI-pro DATASET v1.0 Category: Networking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections.
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept a connection.
    int newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd == -1) {
        perror("accept");
        exit(1);
    }

    // Read the request from the client.
    char request[1024];
    int n = read(newsockfd, request, sizeof(request) - 1);
    if (n == -1) {
        perror("read");
        exit(1);
    }
    request[n] = '\0';

    // Parse the request.
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Send a response to the client.
    char response[1024];
    snprintf(response, sizeof(response), "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>\r\n");
    int m = write(newsockfd, response, strlen(response));
    if (m == -1) {
        perror("write");
        exit(1);
    }

    // Close the connection.
    close(newsockfd);
    close(sockfd);

    return 0;
}