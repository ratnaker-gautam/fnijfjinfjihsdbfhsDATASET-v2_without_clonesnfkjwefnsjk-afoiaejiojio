//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PROXY_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int proxy_socket, client_socket, remote_socket;
    struct sockaddr_in proxy_addr, client_addr, remote_addr;
    socklen_t client_addr_len, remote_addr_len;
    char buffer[BUFFER_SIZE];
    int bytes_read, bytes_written;

    // Create the proxy socket
    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the proxy socket to the proxy port
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PROXY_PORT);
    proxy_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(proxy_socket, (struct sockaddr *) &proxy_addr, sizeof(proxy_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections on the proxy socket
    if (listen(proxy_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Main loop: accept incoming connections and forward them to the remote server
    while (1) {
        // Accept an incoming connection from a client
        client_addr_len = sizeof(client_addr);
        client_socket = accept(proxy_socket, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Read the HTTP request from the client
        bytes_read = read(client_socket, buffer, BUFFER_SIZE);
        if (bytes_read == -1) {
            perror("read");
            close(client_socket);
            continue;
        }

        // Parse the HTTP request to get the hostname and port of the remote server
        char *hostname = strstr(buffer, "Host: ");
        if (hostname == NULL) {
            fprintf(stderr, "Invalid HTTP request: no Host header\n");
            close(client_socket);
            continue;
        }
        hostname += strlen("Host: ");

        char *port = strchr(hostname, ':');
        if (port == NULL) {
            port = "80";
        } else {
            *port = '\0';
            port++;
        }

        // Resolve the hostname and port of the remote server
        struct hostent *remote_host = gethostbyname(hostname);
        if (remote_host == NULL) {
            fprintf(stderr, "Could not resolve hostname: %s\n", hostname);
            close(client_socket);
            continue;
        }

        remote_addr.sin_family = AF_INET;
        remote_addr.sin_port = htons(atoi(port));
        remote_addr.sin_addr.s_addr = ((struct in_addr *) remote_host->h_addr)->s_addr;

        // Create a socket to connect to the remote server
        remote_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (remote_socket == -1) {
            perror("socket");
            close(client_socket);
            continue;
        }

        // Connect to the remote server
        if (connect(remote_socket, (struct sockaddr *) &remote_addr, sizeof(remote_addr)) == -1) {
            perror("connect");
            close(client_socket);
            close(remote_socket);
            continue;
        }

        // Forward the HTTP request to the remote server
        bytes_written = write(remote_socket, buffer, bytes_read);
        if (bytes_written == -1) {
            perror("write");
            close(client_socket);
            close(remote_socket);
            continue;
        }

        // Read the HTTP response from the remote server
        bytes_read = read(remote_socket, buffer, BUFFER_SIZE);
        if (bytes_read == -1) {
            perror("read");
            close(client_socket);
            close(remote_socket);
            continue;
        }

        // Forward the HTTP response to the client
        bytes_written = write(client_socket, buffer, bytes_read);
        if (bytes_written == -1) {
            perror("write");
            close(client_socket);
            close(remote_socket);
            continue;
        }

        // Close the client socket and the remote socket
        close(client_socket);
        close(remote_socket);
    }

    // Close the proxy socket
    close(proxy_socket);

    return EXIT_SUCCESS;
}