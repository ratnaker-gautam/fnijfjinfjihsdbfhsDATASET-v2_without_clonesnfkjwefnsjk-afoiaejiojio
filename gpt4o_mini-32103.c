//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 8192
#define DEFAULT_PORT 80

void print_usage() {
    fprintf(stderr, "Usage: http_client <URL>\n");
    exit(EXIT_FAILURE);
}

void parse_url(const char* url, char* hostname, char* path) {
    if (sscanf(url, "http://%99[^/]/%199[^\0]", hostname, path) < 2) {
        if (sscanf(url, "http://%99[^/]", hostname) == 1) {
            strcpy(path, "");
        } else {
            fprintf(stderr, "Invalid URL format\n");
            exit(EXIT_FAILURE);
        }
    }
}

void send_http_request(int sockfd, const char* hostname, const char* path) {
    char request[BUFFER_SIZE];
    snprintf(request, sizeof(request),
             "GET /%s HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n"
             "\r\n", path, hostname);
    send(sockfd, request, strlen(request), 0);
}

void receive_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("%s", buffer);
    }

    if (bytes_received < 0) {
        perror("Error reading from socket");
        exit(EXIT_FAILURE);
    }
}

int create_socket(const char* hostname) {
    struct hostent* host = gethostbyname(hostname);
    if (host == NULL) {
        fprintf(stderr, "Could not resolve hostname: %s\n", hostname);
        exit(EXIT_FAILURE);
    }

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(DEFAULT_PORT);
    memcpy(&server_addr.sin_addr.s_addr, host->h_addr_list[0], host->h_length);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to connect to server");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

void cleanup(int sockfd) {
    close(sockfd);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        print_usage();
    }

    char hostname[100];
    char path[200] = "";
    parse_url(argv[1], hostname, path);

    int sockfd = create_socket(hostname);
    send_http_request(sockfd, hostname, path);
    receive_response(sockfd);
    cleanup(sockfd);

    return EXIT_SUCCESS;
}