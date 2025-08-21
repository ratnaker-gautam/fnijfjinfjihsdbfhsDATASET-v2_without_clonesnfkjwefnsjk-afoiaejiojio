//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_REQUEST_SIZE 4096

struct sockaddr_in client_addr, server_addr;
int client_fd, server_fd;
char request[MAX_REQUEST_SIZE];

void handle_client() {
    int nbytes;

    // Read the request from the client
    nbytes = read(client_fd, request, MAX_REQUEST_SIZE);
    if (nbytes < 0) {
        perror("read");
        exit(1);
    }

    // Parse the request
    char *host = strstr(request, "Host:");
    if (host == NULL) {
        fprintf(stderr, "Invalid request: no Host header\n");
        exit(1);
    }
    host += strlen("Host:");
    while (*host == ' ') {
        host++;
    }
    char *end_of_host = strchr(host, '\n');
    if (end_of_host == NULL) {
        fprintf(stderr, "Invalid request: no newline after Host header\n");
        exit(1);
    }
    *end_of_host = '\0';

    char *path = strstr(request, "GET ");
    if (path == NULL) {
        fprintf(stderr, "Invalid request: no GET request line\n");
        exit(1);
    }
    path += strlen("GET ");
    char *end_of_path = strchr(path, ' ');
    if (end_of_path == NULL) {
        fprintf(stderr, "Invalid request: no space after GET request line\n");
        exit(1);
    }
    *end_of_path = '\0';

    // Connect to the server
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid host: %s\n", host);
        exit(1);
    }

    if (connect(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    // Send the request to the server
    nbytes = write(server_fd, request, strlen(request));
    if (nbytes < 0) {
        perror("write");
        exit(1);
    }

    // Read the response from the server
    while ((nbytes = read(server_fd, request, MAX_REQUEST_SIZE)) > 0) {
        // Write the response to the client
        nbytes = write(client_fd, request, nbytes);
        if (nbytes < 0) {
            perror("write");
            exit(1);
        }
    }

    if (nbytes < 0) {
        perror("read");
        exit(1);
    }

    // Close the connection to the client
    close(client_fd);
}

int main(int argc, char *argv[]) {
    int listen_fd;
    socklen_t client_len;

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = INADDR_ANY;
    client_addr.sin_port = htons(8080);
    if (bind(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_len = sizeof(client_addr);
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // Handle the client
        handle_client();
    }

    // Close the listening socket
    close(listen_fd);

    return 0;
}