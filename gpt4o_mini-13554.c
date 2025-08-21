//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_BUF 4096
#define PORT 80

void clear_buffer(char *buffer) {
    memset(buffer, 0, MAX_BUF);
}

void die(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void build_http_request(const char *host, const char *path, char *request) {
    sprintf(request, "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", path, host);
}

void parse_http_response(char *response) {
    printf("HTTP Response:\n");

    // Split response into lines
    char *line = strtok(response, "\r\n");
    while (line != NULL) {
        printf("%s\n", line);
        line = strtok(NULL, "\r\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    const char *path = argv[2];

    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        die("Socket creation failed");
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Convert IPv4 address from text to binary form
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        die("Invalid address or address not supported");
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        die("Connection failed");
    }

    char request[MAX_BUF];
    build_http_request(hostname, path, request);

    // Send HTTP request
    if (send(sockfd, request, strlen(request), 0) < 0) {
        die("Send failed");
    }

    char response[MAX_BUF];
    clear_buffer(response);

    // Receive HTTP response
    if (recv(sockfd, response, MAX_BUF - 1, 0) < 0) {
        die("Receive failed");
    }

    // Parse and display the HTTP response
    parse_http_response(response);

    // Close the socket
    close(sockfd);
    return 0;
}