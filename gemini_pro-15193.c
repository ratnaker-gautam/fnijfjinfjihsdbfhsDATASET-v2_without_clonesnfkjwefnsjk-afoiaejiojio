//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_REQUEST_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char request[MAX_REQUEST_SIZE];
    int request_len;

    // Create a TCP socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    client_addr_len = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_fd < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read the request from the client
    request_len = read(client_fd, request, MAX_REQUEST_SIZE);
    if (request_len < 0) {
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
        char response[] = "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nHello, world!";
        write(client_fd, response, strlen(response));
    } else {
        // Send a 405 Method Not Allowed response
        char response[] = "HTTP/1.1 405 Method Not Allowed\nContent-Type: text/plain\n\nMethod Not Allowed";
        write(client_fd, response, strlen(response));
    }

    // Close the connection
    close(client_fd);
    close(server_fd);

    return EXIT_SUCCESS;
}