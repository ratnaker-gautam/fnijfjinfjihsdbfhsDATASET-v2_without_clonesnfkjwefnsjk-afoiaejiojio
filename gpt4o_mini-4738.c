//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8888
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        error("Error reading from client socket");
    }

    buffer[bytes_read] = '\0';

    char method[16], url[256], version[16];
    sscanf(buffer, "%s %s %s", method, url, version);

    // Parse the hostname and path from the URL
    char hostname[256];
    char path[256];
    memset(hostname, 0, sizeof(hostname));
    memset(path, 0, sizeof(path));

    // Strip off the "http://" and split hostname/path
    if (sscanf(url, "http://%255[^/]/%255s", hostname, path) < 1) {
        sscanf(url, "http://%255[^/]", hostname);
    }

    if (strlen(path) == 0) {
        strcpy(path, ""); // Default to root if no path
    }

    // Get a connection to the destination server
    struct hostent *server = gethostbyname(hostname);
    if (server == NULL) {
        error("No such host");
    }

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket to server");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // HTTP port
    memcpy(&server_addr.sin_addr.s_addr, server->h_addr, server->h_length);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error connecting to server");
    }

    // Forward the HTTP request to the server
    char request[BUFFER_SIZE];
    snprintf(request, sizeof(request), "%s %s HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", method, path, hostname);
    write(server_socket, request, strlen(request));

    // Read the response from the server and send it back to the client
    while ((bytes_read = read(server_socket, buffer, sizeof(buffer) - 1)) > 0) {
        write(client_socket, buffer, bytes_read);
    }

    close(server_socket);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        error("Error opening socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Error binding socket");
    }

    listen(server_socket, 5);
    printf("Proxy server running on port %d...\n", PORT);

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_len);
        if (client_socket < 0) {
            error("Error accepting client connection");
        }
        printf("Connected to client\n");
        handle_client(client_socket);
    }

    close(server_socket);
    return 0;
}