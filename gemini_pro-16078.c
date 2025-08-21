//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Set up the socket address.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the address.
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        return EXIT_FAILURE;
    }

    // Listen for connections.
    if (listen(sockfd, 5) < 0) {
        perror("Error listening for connections");
        return EXIT_FAILURE;
    }

    while (1) {
        // Accept a connection.
        int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (connfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Read the request from the client.
        char request[1024];
        int nread = read(connfd, request, sizeof(request) - 1);
        if (nread < 0) {
            perror("Error reading request");
            close(connfd);
            continue;
        }

        // Parse the request.
        char *method = strtok(request, " ");
        char *uri = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Create the response.
        char response[1024];
        sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");

        // Write the response to the client.
        int nwritten = write(connfd, response, strlen(response));
        if (nwritten < 0) {
            perror("Error writing response");
            close(connfd);
            continue;
        }

        // Close the connection.
        close(connfd);
    }

    // Close the socket.
    close(sockfd);

    return EXIT_SUCCESS;
}