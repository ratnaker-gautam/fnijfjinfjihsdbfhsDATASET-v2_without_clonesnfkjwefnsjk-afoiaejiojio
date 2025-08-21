//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>

#define PROXY_PORT 8080
#define MAX_BUF_SIZE 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buf[MAX_BUF_SIZE];
    int nbytes;

    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the server address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PROXY_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the server socket to the address and port
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming client connections
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept an incoming client connection
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Read the HTTP request from the client
        nbytes = read(client_socket, buf, MAX_BUF_SIZE);
        if (nbytes == -1) {
            perror("read");
            close(client_socket);
            continue;
        }

        // Parse the HTTP request
        char *host = NULL;
        char *path = NULL;
        char *port = "80";
        if (sscanf(buf, "GET %s HTTP/1.1\r\nHost: %s:%s\r\n\r\n", path, host, port) == 3) {
            // Connect to the destination server
            int dest_socket = socket(AF_INET, SOCK_STREAM, 0);
            if (dest_socket == -1) {
                perror("socket");
                close(client_socket);
                continue;
            }

            struct sockaddr_in dest_addr;
            dest_addr.sin_family = AF_INET;
            dest_addr.sin_port = htons(atoi(port));
            dest_addr.sin_addr.s_addr = inet_addr(host);

            if (connect(dest_socket, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) == -1) {
                perror("connect");
                close(client_socket);
                close(dest_socket);
                continue;
            }

            // Send the HTTP request to the destination server
            write(dest_socket, buf, nbytes);

            // Read the HTTP response from the destination server
            char dest_buf[MAX_BUF_SIZE];
            int dest_nbytes;
            while ((dest_nbytes = read(dest_socket, dest_buf, MAX_BUF_SIZE)) > 0) {
                // Send the HTTP response to the client
                write(client_socket, dest_buf, dest_nbytes);
            }

            // Close the connections
            close(client_socket);
            close(dest_socket);
        } else {
            // Invalid HTTP request
            write(client_socket, "HTTP/1.1 400 Bad Request\r\n\r\n", 27);
            close(client_socket);
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}