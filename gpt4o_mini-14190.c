//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define SERVER_PORT 80
#define BUFFER_SIZE 8192

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void build_http_request(char *request, const char *host, const char *path) {
    sprintf(request, "GET %s HTTP/1.1\r\n"
                    "Host: %s\r\n"
                    "Connection: close\r\n\r\n", path, host);
}

void parse_http_response(char *response) {
    char *status_line = strtok(response, "\r\n");
    printf("%s\n", status_line);
    printf("Header Information:\n");

    char *header_line;
    while ((header_line = strtok(NULL, "\r\n")) != NULL && strlen(header_line) > 0) {
        printf("%s\n", header_line);
    }

    printf("\nBody:\n");
    printf("%s\n", strtok(NULL, "\0"));
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *host = argv[1];
    const char *path = argv[2];
    char request[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handle_error("Socket creation failed");
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address");
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection failed");
    }

    build_http_request(request, host, path);
    send(sockfd, request, strlen(request), 0);

    int received_bytes = read(sockfd, response, BUFFER_SIZE - 1);
    if (received_bytes < 0) {
        handle_error("Failed to read response");
    }

    response[received_bytes] = '\0'; // Null-terminate the response
    parse_http_response(response);

    close(sockfd);
    return 0;
}