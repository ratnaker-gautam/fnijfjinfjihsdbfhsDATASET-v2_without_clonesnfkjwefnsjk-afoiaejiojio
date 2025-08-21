//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return 1;
    }

    // Accept connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (clientfd == -1) {
            perror("accept");
            continue;
        }

        // Read the request
        char request[1024];
        int request_len = read(clientfd, request, sizeof(request));
        if (request_len == -1) {
            perror("read");
            continue;
        }

        // Parse the request
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the method is GET
        if (strcmp(method, "GET") != 0) {
            // Send a 405 Method Not Allowed response
            char response[] = "HTTP/1.1 405 Method Not Allowed\r\n\r\n";
            write(clientfd, response, sizeof(response));
            close(clientfd);
            continue;
        }

        // Check if the path is /
        if (strcmp(path, "/") == 0) {
            // Send a 200 OK response with a simple HTML page
            char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>";
            write(clientfd, response, sizeof(response));
        } else {
            // Send a 404 Not Found response
            char response[] = "HTTP/1.1 404 Not Found\r\n\r\n";
            write(clientfd, response, sizeof(response));
        }

        // Close the connection
        close(clientfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}