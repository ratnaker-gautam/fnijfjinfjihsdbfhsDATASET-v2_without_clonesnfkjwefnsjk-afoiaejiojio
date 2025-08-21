//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXLINE 1024
#define PORT 80

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void http_get(const char *host, const char *path) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buffer[MAXLINE];
    char request[MAXLINE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Socket creation failed");
    }

    // Initialize server address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert host to IP address
    if (inet_pton(AF_INET, host, &serv_addr.sin_addr) <= 0) {
        error("Invalid address / Address not supported");
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("Connection to the server failed");
    }

    // Prepare the HTTP GET request
    snprintf(request, sizeof(request), "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", path, host);

    // Send the request
    send(sockfd, request, strlen(request), 0);
    printf("Request sent:\n%s\n", request);

    // Read the response
    int n;
    while ((n = read(sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = '\0'; // Null-terminate the buffer
        printf("%s", buffer);
    }

    if (n < 0) {
        error("Read error");
    }

    // Close the socket
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <path>\n", argv[0]);
        exit(1);
    }

    const char *host = argv[1];
    const char *path = argv[2];

    http_get(host, path);

    return 0;
}