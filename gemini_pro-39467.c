//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum request size
#define MAX_REQUEST_SIZE 1024

// Define the port number
#define PORT 8080

// Define the response headers
#define HTTP_OK "HTTP/1.1 200 OK\r\n"
#define CONTENT_TYPE_HTML "Content-Type: text/html\r\n"
#define CONTENT_TYPE_TEXT "Content-Type: text/plain\r\n"
#define CONNECTION_CLOSE "Connection: close\r\n\r\n"

// Main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Main loop
    while (1) {
        // Accept a connection
        struct sockaddr_in client_addr;
        socklen_t client_addrlen = sizeof(client_addr);
        int clientfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addrlen);
        if (clientfd < 0) {
            perror("accept");
            continue;
        }

        // Read the request
        char request[MAX_REQUEST_SIZE];
        int request_len = read(clientfd, request, MAX_REQUEST_SIZE - 1);
        if (request_len < 0) {
            perror("read");
            close(clientfd);
            continue;
        }
        request[request_len] = '\0';

        // Parse the request
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check the request method
        if (strcmp(method, "GET") != 0) {
            // Send a 405 Method Not Allowed response
            char response[] = "HTTP/1.1 405 Method Not Allowed\r\n"
                              "Content-Type: text/plain\r\n"
                              "Connection: close\r\n\r\n"
                              "405 Method Not Allowed";
            write(clientfd, response, strlen(response));
            close(clientfd);
            continue;
        }

        // Check the request path
        if (strcmp(path, "/") == 0) {
            // Send a 200 OK response with an HTML document
            char response[] = "HTTP/1.1 200 OK\r\n"
                              "Content-Type: text/html\r\n"
                              "Connection: close\r\n\r\n"
                              "<h1>Hello, world!</h1>";
            write(clientfd, response, strlen(response));
        } else if (strcmp(path, "/text") == 0) {
            // Send a 200 OK response with a text document
            char response[] = "HTTP/1.1 200 OK\r\n"
                              "Content-Type: text/plain\r\n"
                              "Connection: close\r\n\r\n"
                              "Hello, world!";
            write(clientfd, response, strlen(response));
        } else {
            // Send a 404 Not Found response
            char response[] = "HTTP/1.1 404 Not Found\r\n"
                              "Content-Type: text/plain\r\n"
                              "Connection: close\r\n\r\n"
                              "404 Not Found";
            write(clientfd, response, strlen(response));
        }

        // Close the connection
        close(clientfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}