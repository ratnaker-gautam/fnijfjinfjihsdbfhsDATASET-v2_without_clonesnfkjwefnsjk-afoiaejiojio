//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: post-apocalyptic
// Welcome to the Wasteland, wanderer. This twisted realm once teemed with life, but now it's a barren expanse haunted by the echoes of a forgotten world. As you navigate these desolate lands, you'll need a way to communicate with the remnants of civilization. That's where our post-apocalyptic HTTP proxy comes in.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port on which our proxy will listen for incoming connections.
#define PROXY_PORT 8080

// Define the maximum size of the buffer we'll use to receive data from clients.
#define BUFFER_SIZE 1024

// Function to handle incoming client connections.
void handle_client(int client_socket) {
    // Declare a buffer to receive data from the client.
    char buffer[BUFFER_SIZE];

    // Receive the HTTP request from the client.
    int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (bytes_received == -1) {
        perror("recv");
        close(client_socket);
        return;
    }

    // Parse the HTTP request to extract the target host and URI.
    char *host_start = strstr(buffer, "Host: ");
    if (host_start == NULL) {
        fprintf(stderr, "Invalid HTTP request: no Host header found.\n");
        close(client_socket);
        return;
    }
    char *host_end = strchr(host_start, '\r');
    if (host_end == NULL) {
        fprintf(stderr, "Invalid HTTP request: no Host header found.\n");
        close(client_socket);
        return;
    }
    char *host = malloc(host_end - host_start);
    strncpy(host, host_start + 6, host_end - host_start - 6);

    char *uri_start = strstr(buffer, "GET ");
    if (uri_start == NULL) {
        fprintf(stderr, "Invalid HTTP request: no GET method found.\n");
        close(client_socket);
        return;
    }
    char *uri_end = strchr(uri_start, ' ');
    if (uri_end == NULL) {
        fprintf(stderr, "Invalid HTTP request: no GET method found.\n");
        close(client_socket);
        return;
    }
    char *uri = malloc(uri_end - uri_start);
    strncpy(uri, uri_start + 4, uri_end - uri_start - 4);

    // Resolve the target host's IP address.
    struct hostent *host_info = gethostbyname(host);
    if (host_info == NULL) {
        fprintf(stderr, "Could not resolve host name: %s\n", host);
        close(client_socket);
        return;
    }

    // Create a socket for connecting to the target host.
    int target_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (target_socket == -1) {
        perror("socket");
        close(client_socket);
        return;
    }

    // Connect to the target host.
    struct sockaddr_in target_address;
    target_address.sin_family = AF_INET;
    target_address.sin_port = htons(80);
    target_address.sin_addr = *(struct in_addr *) host_info->h_addr;
    if (connect(target_socket, (struct sockaddr *) &target_address, sizeof(target_address)) == -1) {
        perror("connect");
        close(client_socket);
        return;
    }

    // Forward the HTTP request to the target host.
    if (send(target_socket, buffer, bytes_received, 0) == -1) {
        perror("send");
        close(client_socket);
        return;
    }

    // Receive the HTTP response from the target host.
    char response_buffer[BUFFER_SIZE];
    int response_bytes_received = recv(target_socket, response_buffer, BUFFER_SIZE, 0);
    if (response_bytes_received == -1) {
        perror("recv");
        close(client_socket);
        return;
    }

    // Forward the HTTP response to the client.
    if (send(client_socket, response_buffer, response_bytes_received, 0) == -1) {
        perror("send");
        close(client_socket);
        return;
    }

    // Clean up.
    close(client_socket);
    close(target_socket);
}

// Function to listen for incoming connections on the proxy port.
void listen_for_clients() {
    // Create a socket for listening for incoming connections.
    int listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the proxy port.
    struct sockaddr_in listen_address;
    listen_address.sin_family = AF_INET;
    listen_address.sin_port = htons(PROXY_PORT);
    listen_address.sin_addr.s_addr = INADDR_ANY;
    if (bind(listen_socket, (struct sockaddr *) &listen_address, sizeof(listen_address)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(listen_socket, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections and handle them in a separate thread.
    while (1) {
        int client_socket = accept(listen_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }
        pthread_t thread;
        pthread_create(&thread, NULL, (void *) handle_client, (void *) client_socket);
    }

    // Close the listening socket.
    close(listen_socket);
}

// Entry point of the program.
int main() {
    // Launch the proxy server.
    listen_for_clients();

    return 0;
}