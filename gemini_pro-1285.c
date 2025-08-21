//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define HTTP_PORT 80
#define PROXY_PORT 8080

typedef struct sockaddr_in sockaddr_in;
typedef struct sockaddr sockaddr;

int main() {
    // Create a listening socket for the proxy
    int proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the listening socket to the proxy port
    sockaddr_in proxy_addr;
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(PROXY_PORT);
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(proxy_socket, (sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Start listening for incoming connections
    if (listen(proxy_socket, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main loop: accept incoming connections and handle HTTP requests
    while (1) {
        // Accept an incoming connection
        sockaddr_in client_addr;
        socklen_t client_addr_size = sizeof(client_addr);
        int client_socket = accept(proxy_socket, (sockaddr *)&client_addr, &client_addr_size);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Receive the HTTP request from the client
        char request[1024];
        int request_length = recv(client_socket, request, sizeof(request), 0);
        if (request_length == -1) {
            perror("recv");
            close(client_socket);
            continue;
        }

        // Parse the HTTP request
        char *host = NULL;
        char *path = NULL;
        char *method = NULL;

        if (strstr(request, "GET ") != NULL) {
            method = "GET";
        } else if (strstr(request, "POST ") != NULL) {
            method = "POST";
        } else {
            // Unsupported HTTP method
            close(client_socket);
            continue;
        }

        char *request_line = strtok(request, "\r\n");
        char *request_headers = strtok(NULL, "\r\n");
        while (request_headers != NULL) {
            if (strstr(request_headers, "Host: ") != NULL) {
                host = request_headers + 6;
            } else if (strstr(request_headers, "Path: ") != NULL) {
                path = request_headers + 6;
            }
            request_headers = strtok(NULL, "\r\n");
        }

        // Check if the host and path are valid
        if (host == NULL || path == NULL) {
            // Invalid HTTP request
            close(client_socket);
            continue;
        }

        // Create a connection to the destination server
        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket == -1) {
            perror("socket");
            close(client_socket);
            continue;
        }

        sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(HTTP_PORT);
        server_addr.sin_addr.s_addr = inet_addr(host);

        if (connect(server_socket, (sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("connect");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Send the HTTP request to the destination server
        if (send(server_socket, request, request_length, 0) == -1) {
            perror("send");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Receive the HTTP response from the destination server
        char response[1024];
        int response_length = recv(server_socket, response, sizeof(response), 0);
        if (response_length == -1) {
            perror("recv");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Send the HTTP response to the client
        if (send(client_socket, response, response_length, 0) == -1) {
            perror("send");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Close the client and server sockets
        close(client_socket);
        close(server_socket);
    }

    // Close the listening socket
    close(proxy_socket);

    return EXIT_SUCCESS;
}