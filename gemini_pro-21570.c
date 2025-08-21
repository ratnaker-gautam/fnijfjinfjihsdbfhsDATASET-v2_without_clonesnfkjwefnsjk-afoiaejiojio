//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define HTTP_PORT 80
#define BUFFER_SIZE 1024

int main() {
    // Create a listening socket
    int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the HTTP port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(HTTP_PORT);
    int bind_result = bind(listening_socket, (struct sockaddr *) &server_address, sizeof(server_address));
    if (bind_result == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    int listen_result = listen(listening_socket, SOMAXCONN);
    if (listen_result == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main loop: accept incoming connections and handle requests
    while (1) {
        // Accept an incoming connection
        int client_socket = accept(listening_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Read the HTTP request from the client
        char request[BUFFER_SIZE];
        int request_length = read(client_socket, request, BUFFER_SIZE);
        if (request_length == -1) {
            perror("read");
            close(client_socket);
            continue;
        }

        // Parse the HTTP request
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid
        if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            // Send a 400 Bad Request response
            char response[] = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
            write(client_socket, response, strlen(response));
            close(client_socket);
            continue;
        }

        // Get the hostname and port of the target server
        char *hostname = strtok(path, "/");
        char *port = strtok(NULL, "/");
        if (port == NULL) {
            port = "80";
        }

        // Create a socket to the target server
        int server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket == -1) {
            perror("socket");
            close(client_socket);
            continue;
        }

        // Resolve the hostname to an IP address
        struct hostent *host = gethostbyname(hostname);
        if (host == NULL) {
            perror("gethostbyname");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Connect to the target server
        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr(inet_ntoa(*((struct in_addr *) host->h_addr)));
        server_addr.sin_port = htons(atoi(port));
        int connect_result = connect(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr));
        if (connect_result == -1) {
            perror("connect");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Forward the HTTP request to the target server
        write(server_socket, request, request_length);

        // Read the HTTP response from the target server
        char response[BUFFER_SIZE];
        int response_length = read(server_socket, response, BUFFER_SIZE);
        if (response_length == -1) {
            perror("read");
            close(client_socket);
            close(server_socket);
            continue;
        }

        // Forward the HTTP response to the client
        write(client_socket, response, response_length);

        // Close the client socket and the server socket
        close(client_socket);
        close(server_socket);
    }

    // Close the listening socket
    close(listening_socket);

    return EXIT_SUCCESS;
}