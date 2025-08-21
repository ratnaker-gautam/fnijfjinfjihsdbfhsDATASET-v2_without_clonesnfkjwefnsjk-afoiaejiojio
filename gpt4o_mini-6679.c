//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAXLINE 4096
#define PORT 80

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void http_get(const char *host, const char *path) {
    int sockfd;
    struct sockaddr_in servaddr;
    char sendline[MAXLINE], recvline[MAXLINE];

    // Creating the socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Socket creation failed");
    }

    // Setting up the server address struct
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);

    // Converting the host IP
    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Establishing the connection
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        error("Connection failed");
    }

    // Forming the GET request
    snprintf(sendline, sizeof(sendline),
             "GET %s HTTP/1.0\r\nHost: %s\r\n\r\n", path, host);

    // Sending the GET request
    if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
        error("Send failed");
    }

    // Receiving the response
    printf("Response from server:\n");
    while (recv(sockfd, recvline, sizeof(recvline) - 1, 0) > 0) {
        printf("%s", recvline);
        memset(recvline, 0, sizeof(recvline)); // Clear the buffer
    }

    // Closing the socket
    close(sockfd);
}

int main(int argc, char **argv) {
    // Validate inputs
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <host> <path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Extracting host and path from command line arguments
    const char *host = argv[1];
    const char *path = argv[2];

    printf("Welcome to the Simple HTTP Client!\n");
    printf("Attempting to connect to %s on path %s...\n", host, path);

    // Making the HTTP GET request
    http_get(host, path);

    printf("\nDone!\n");
    return 0;
}