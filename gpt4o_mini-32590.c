//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 4096

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void make_socket_non_blocking(int socket_fd) {
    int flags = fcntl(socket_fd, F_GETFL, 0);
    fcntl(socket_fd, F_SETFL, flags | O_NONBLOCK);
}

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    ssize_t n = read(client_fd, buffer, BUFFER_SIZE);
    if (n <= 0) {
        close(client_fd);
        return;
    }

    // Parsing the HTTP request (simplistic)
    printf("Received request: \n%s\n", buffer);
    
    // Getting the target URL from the HTTP request line
    char *method = strtok(buffer, " ");
    char *url = strtok(NULL, " ");
    
    if (url == NULL) {
        close(client_fd);
        return;
    }
    
    // Remove the "http://" prefix if it exists
    if (strncmp(url, "http://", 7) == 0) {
        url += 7; // skip "http://"
    }
    
    // Find the end of hostname
    char *host_end = strchr(url, '/');
    size_t host_length = (host_end != NULL) ? (host_end - url) : strlen(url);
    
    char hostname[host_length + 1];
    strncpy(hostname, url, host_length);
    hostname[host_length] = '\0';

    printf("Connecting to: %s\n", hostname);

    struct sockaddr_in server_addr;
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_fd < 0) {
        error("Socket creation failed");
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, hostname, &server_addr.sin_addr);
    
    if (connect(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection to server failed");
    }

    // Forward the request to the actual server
    write(server_fd, buffer, n);

    // Receive the response from the server
    memset(buffer, 0, BUFFER_SIZE);
    while ((n = read(server_fd, buffer, BUFFER_SIZE)) > 0) {
        write(client_fd, buffer, n);
    }

    // Clean up the sockets
    close(server_fd);
    close(client_fd);
}

int main() {
    int proxy_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create socket
    proxy_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_fd < 0) {
        error("Could not create socket");
    }

    // Set up the address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(proxy_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Bind failed");
    }

    // Start listening
    if (listen(proxy_fd, 5) < 0) {
        error("Listen failed");
    }
    
    printf("Proxy server on port %d\n", PORT);

    while (1) {
        int client_fd = accept(proxy_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Accept failed - ignoring");
            continue;
        }

        // Handle the client
        handle_client(client_fd);
    }

    // Clean up (this part will never be reached in this loop)
    close(proxy_fd);
    return 0;
}