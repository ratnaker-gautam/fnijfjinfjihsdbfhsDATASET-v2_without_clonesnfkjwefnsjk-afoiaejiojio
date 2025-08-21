//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Unable to create socket");
        return EXIT_FAILURE;
    }

    // Set up the socket address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, "google.com", &server_addr.sin_addr) <= 0) {
        perror("Unable to convert IP address");
        return EXIT_FAILURE;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Unable to connect to server");
        return EXIT_FAILURE;
    }

    // Send an HTTP request
    const char *request = "GET /index.html HTTP/1.1\nHost: google.com\n\n";
    if (write(sockfd, request, strlen(request)) < 0) {
        perror("Unable to send HTTP request");
        return EXIT_FAILURE;
    }

    // Receive the HTTP response
    char buffer[MAX_BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = read(sockfd, buffer, MAX_BUFFER_SIZE);
    if (bytes_received < 0) {
        perror("Unable to receive HTTP response");
        return EXIT_FAILURE;
    }

    // Print the HTTP response
    printf("%s", buffer);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}