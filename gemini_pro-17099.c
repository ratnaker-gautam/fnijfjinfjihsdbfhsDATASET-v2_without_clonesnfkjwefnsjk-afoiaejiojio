//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define MAX_HEADER_SIZE 4096

// Define the proxy server's address and port
#define PROXY_ADDR "127.0.0.1"
#define PROXY_PORT 8080

// Define the target server's address and port
#define TARGET_ADDR "www.example.com"
#define TARGET_PORT 80

// Function to handle incoming client requests
int handle_client_request(int client_socket) {
    // Create a buffer to store the HTTP request from the client
    char request[BUFFER_SIZE];

    // Read the HTTP request from the client
    int bytes_read = recv(client_socket, request, BUFFER_SIZE, 0);

    if (bytes_read == -1) {
        perror("recv");
        return -1;
    } else if (bytes_read == 0) {
        // The client has closed the connection
        return 0;
    }

    // Parse the HTTP request to get the target URL
    char *url_start = strstr(request, "http://");

    if (url_start == NULL) {
        // The request is not a valid HTTP request
        return -1;
    }

    char *url_end = strchr(url_start, ' ');

    if (url_end == NULL) {
        // The request is not a valid HTTP request
        return -1;
    }

    int url_length = url_end - url_start;
    char url[url_length + 1];
    strncpy(url, url_start, url_length);
    url[url_length] = '\0';

    // Extract the host and port from the URL
    char *host_start = strstr(url, "://");

    if (host_start == NULL) {
        // The URL is not a valid URL
        return -1;
    }

    host_start += 3;
    char *host_end = strchr(host_start, ':');

    if (host_end == NULL) {
        // The URL does not specify a port
        host_end = strchr(host_start, '/');

        if (host_end == NULL) {
            // The URL is not a valid URL
            return -1;
        }
    }

    int host_length = host_end - host_start;
    char host[host_length + 1];
    strncpy(host, host_start, host_length);
    host[host_length] = '\0';

    int port = 80;

    if (host_end != NULL) {
        char *port_start = host_end + 1;
        char *port_end = strchr(port_start, '/');

        if (port_end == NULL) {
            // The URL does not specify a path
            port_end = host_end + strlen(host_end);
        }

        int port_length = port_end - port_start;
        char port_string[port_length + 1];
        strncpy(port_string, port_start, port_length);
        port_string[port_length] = '\0';

        port = atoi(port_string);
    }

    // Create a socket to connect to the target server
    int target_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (target_socket == -1) {
        perror("socket");
        return -1;
    }

    // Connect to the target server
    struct sockaddr_in target_addr;
    memset(&target_addr, 0, sizeof(target_addr));
    target_addr.sin_family = AF_INET;
    target_addr.sin_port = htons(port);
    target_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(target_socket, (struct sockaddr *)&target_addr, sizeof(target_addr)) == -1) {
        perror("connect");
        return -1;
    }

    // Send the HTTP request to the target server
    int bytes_sent = send(target_socket, request, bytes_read, 0);

    if (bytes_sent == -1) {
        perror("send");
        return -1;
    }

    // Receive the HTTP response from the target server
    char response[BUFFER_SIZE];
    bytes_read = recv(target_socket, response, BUFFER_SIZE, 0);

    if (bytes_read == -1) {
        perror("recv");
        return -1;
    } else if (bytes_read == 0) {
        // The target server has closed the connection
        return 0;
    }

    // Send the HTTP response to the client
    bytes_sent = send(client_socket, response, bytes_read, 0);

    if (bytes_sent == -1) {
        perror("send");
        return -1;
    }

    // Close the connection to the target server
    close(target_socket);

    return 0;
}

// Main function
int main() {
    // Create a socket to listen for incoming client connections
    int listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        perror("socket");
        return 1;
    }

    // Set the socket to be reusable
    int reuseaddr = 1;

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr)) == -1) {
        perror("setsockopt");
        return 1;
    }

    // Bind the socket to the proxy server's address and port
    struct sockaddr_in listen_addr;
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(PROXY_PORT);
    listen_addr.sin_addr.s_addr = inet_addr(PROXY_ADDR);

    if (bind(listen_socket, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming client connections
    if (listen(listen_socket, 5) == -1) {
        perror("listen");
        return 1;
    }

    // Accept incoming client connections and handle them in a loop
    while (1) {
        // Accept an incoming client connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_addr_len);

        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Handle the client request
        handle_client_request(client_socket);

        // Close the connection to the client
        close(client_socket);
    }

    // Close the listening socket
    close(listen_socket);

    return 0;
}