//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    // Define the server's address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the server's address and port
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int clientfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (clientfd < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read the request from the client
    char request[1024];
    int n = read(clientfd, request, sizeof(request));
    if (n < 0) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Handle the request
    if (strcmp(method, "GET") == 0) {
        // Send the response
        char response[1024];
        sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: %d\r\n\r\nHello, world!", strlen("Hello, world!"));
        write(clientfd, response, strlen(response));
    } else {
        // Send a 405 Method Not Allowed response
        char response[1024];
        sprintf(response, "HTTP/1.1 405 Method Not Allowed\r\nContent-Type: text/plain\r\nContent-Length: %d\r\n\r\nMethod %s not allowed", strlen("Method not allowed"), method);
        write(clientfd, response, strlen(response));
    }

    // Close the client connection
    close(clientfd);

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}