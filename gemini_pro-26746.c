//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// A curious HTTP proxy server that wears a top hat and monocle
int main(int argc, char **argv) {

    // Initialize variables
    int listening_socket, client_socket, remote_socket;
    struct sockaddr_in listening_addr, client_addr, remote_addr;
    socklen_t client_addr_len, remote_addr_len;
    char buffer[1024];

    // Create the listening socket
    listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the listening address
    memset(&listening_addr, 0, sizeof(listening_addr));
    listening_addr.sin_family = AF_INET;
    listening_addr.sin_port = htons(8080);
    listening_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the listening socket to the listening address
    if (bind(listening_socket, (struct sockaddr *)&listening_addr, sizeof(listening_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(listening_socket, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Loop forever, accepting incoming connections and proxying requests
    while (1) {

        // Accept an incoming connection
        client_socket = accept(listening_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Read the HTTP request from the client
        memset(buffer, 0, sizeof(buffer));
        if (read(client_socket, buffer, sizeof(buffer)) == -1) {
            perror("read");
            close(client_socket);
            continue;
        }

        // Parse the HTTP request
        char *host = strstr(buffer, "Host: ");
        if (host == NULL) {
            close(client_socket);
            continue;
        }
        host += 6;
        char *end_of_host = strchr(host, '\n');
        *end_of_host = '\0';

        char *path = strstr(buffer, "GET /");
        if (path == NULL) {
            close(client_socket);
            continue;
        }
        path += 5;
        char *end_of_path = strchr(path, ' ');
        *end_of_path = '\0';

        // Connect to the remote server
        remote_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (remote_socket == -1) {
            perror("socket");
            close(client_socket);
            continue;
        }

        memset(&remote_addr, 0, sizeof(remote_addr));
        remote_addr.sin_family = AF_INET;
        remote_addr.sin_port = htons(80);
        if (inet_aton(host, &remote_addr.sin_addr) == 0) {
            close(remote_socket);
            close(client_socket);
            continue;
        }

        if (connect(remote_socket, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) == -1) {
            perror("connect");
            close(remote_socket);
            close(client_socket);
            continue;
        }

        // Send the HTTP request to the remote server
        if (write(remote_socket, buffer, strlen(buffer)) == -1) {
            perror("write");
            close(remote_socket);
            close(client_socket);
            continue;
        }

        // Read the HTTP response from the remote server
        memset(buffer, 0, sizeof(buffer));
        if (read(remote_socket, buffer, sizeof(buffer)) == -1) {
            perror("read");
            close(remote_socket);
            close(client_socket);
            continue;
        }

        // Send the HTTP response to the client
        if (write(client_socket, buffer, strlen(buffer)) == -1) {
            perror("write");
            close(remote_socket);
            close(client_socket);
            continue;
        }

        // Close the client and remote sockets
        close(client_socket);
        close(remote_socket);
    }

    // Close the listening socket
    close(listening_socket);

    return EXIT_SUCCESS;
}