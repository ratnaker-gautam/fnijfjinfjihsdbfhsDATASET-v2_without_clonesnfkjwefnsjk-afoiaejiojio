//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the socket address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the HTTP request
    const char *request = "GET / HTTP/1.1\nHost: 127.0.0.1\nConnection: close\n\n";
    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the HTTP response
    char buffer[1024];
    int nbytes;
    while ((nbytes = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        printf("%.*s", nbytes, buffer);
    }
    if (nbytes < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}