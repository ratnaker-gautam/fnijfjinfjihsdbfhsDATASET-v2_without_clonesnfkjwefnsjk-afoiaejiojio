//GPT-4o-mini DATASET v1.0 Category: Building a HTTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <errno.h>

#define BUFFER_SIZE 4096
#define MAX_URL_LENGTH 2048
#define DEFAULT_PORT 80

typedef struct {
    char host[MAX_URL_LENGTH];
    char path[MAX_URL_LENGTH];
    int port;
} HttpRequest;

void parse_url(const char *url, HttpRequest *request) {
    const char *scheme = "http://";
    if (strncmp(url, scheme, strlen(scheme)) == 0) {
        url += strlen(scheme);
    }

    char *path_start = strchr(url, '/');
    if (path_start) {
        strncpy(request->host, url, path_start - url);
        request->host[path_start - url] = '\0';
        strcpy(request->path, path_start);
    } else {
        strcpy(request->host, url);
        strcpy(request->path, "/");
    }

    request->port = DEFAULT_PORT;
    char *port_start = strchr(request->host, ':');
    if (port_start) {
        *port_start = '\0';
        request->port = atoi(port_start + 1);
    }
}

void send_http_request(const HttpRequest *request) {
    int sock;
    struct sockaddr_in server_addr;
    char request_buffer[BUFFER_SIZE];
    char response_buffer[BUFFER_SIZE];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(request->port);
    
    if (inet_pton(AF_INET, request->host, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(sock);
        exit(EXIT_FAILURE);
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock);
        exit(EXIT_FAILURE);
    }

    snprintf(request_buffer, sizeof(request_buffer), 
             "GET %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n",
             request->path, request->host);

    send(sock, request_buffer, strlen(request_buffer), 0);
    printf("Request sent:\n%s\n", request_buffer);

    int bytes_received;
    while ((bytes_received = recv(sock, response_buffer, sizeof(response_buffer) - 1, 0)) > 0) {
        response_buffer[bytes_received] = '\0';
        printf("%s", response_buffer);
    }

    if (bytes_received < 0) {
        perror("Receive failed");
    }

    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <http_url>\n", argv[0]);
        return EXIT_FAILURE;
    }

    HttpRequest request;
    memset(&request, 0, sizeof(request));
    
    parse_url(argv[1], &request);
    send_http_request(&request);

    return EXIT_SUCCESS;
}