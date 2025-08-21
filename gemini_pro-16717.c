//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(struct sockaddr_in);
    char buffer[MAX_SIZE];

    // Create a server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    // Set server address
    memset(&server_addr, 0, addr_len);
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the server socket to the address
    if (bind(server_fd, (struct sockaddr *) &server_addr, addr_len) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        // Accept incoming connection
        client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &addr_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // Read the request from the client
        memset(buffer, 0, MAX_SIZE);
        if (read(client_fd, buffer, MAX_SIZE) < 0) {
            perror("read");
            close(client_fd);
            continue;
        }

        // Parse the request
        char *method = strtok(buffer, " ");
        char *uri = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid
        if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            close(client_fd);
            continue;
        }

        // Send the request to the remote server
        int remote_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (remote_fd < 0) {
            perror("socket");
            close(client_fd);
            continue;
        }

        // Parse the hostname and port from the URI
        char *hostname = strtok(uri, "/");
        char *port = strtok(NULL, "/");
        if (port == NULL) {
            port = "80";
        }

        // Set remote server address
        struct sockaddr_in remote_addr;
        memset(&remote_addr, 0, addr_len);
        remote_addr.sin_family = AF_INET;
        remote_addr.sin_addr.s_addr = inet_addr(hostname);
        remote_addr.sin_port = htons(atoi(port));

        // Connect to the remote server
        if (connect(remote_fd, (struct sockaddr *) &remote_addr, addr_len) < 0) {
            perror("connect");
            close(remote_fd);
            close(client_fd);
            continue;
        }

        // Send the request to the remote server
        if (write(remote_fd, buffer, strlen(buffer)) < 0) {
            perror("write");
            close(remote_fd);
            close(client_fd);
            continue;
        }

        // Read the response from the remote server
        memset(buffer, 0, MAX_SIZE);
        if (read(remote_fd, buffer, MAX_SIZE) < 0) {
            perror("read");
            close(remote_fd);
            close(client_fd);
            continue;
        }

        // Send the response to the client
        if (write(client_fd, buffer, strlen(buffer)) < 0) {
            perror("write");
            close(remote_fd);
            close(client_fd);
            continue;
        }

        // Close the remote server connection
        close(remote_fd);

        // Close the client connection
        close(client_fd);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}