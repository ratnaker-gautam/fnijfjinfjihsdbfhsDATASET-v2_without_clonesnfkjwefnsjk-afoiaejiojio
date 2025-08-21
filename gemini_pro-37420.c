//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80

int main() {

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Accept connections
    while (1) {
        int connfd = accept(sockfd, (struct sockaddr *) NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Read the request
        char request[1024];
        int n = read(connfd, request, sizeof(request) - 1);
        if (n == -1) {
            perror("read");
            close(connfd);
            continue;
        }
        request[n] = '\0';

        // Parse the request
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *protocol = strtok(NULL, "\r\n");

        // Send the response
        char response[1024];
        if (strcmp(method, "GET") == 0) {
            if (strcmp(path, "/") == 0) {
                sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");
            } else {
                sprintf(response, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>");
            }
        } else {
            sprintf(response, "HTTP/1.1 405 Method Not Allowed\r\nContent-Type: text/html\r\n\r\n<h1>405 Method Not Allowed</h1>");
        }

        if (write(connfd, response, strlen(response)) == -1) {
            perror("write");
            close(connfd);
            continue;
        }

        // Close the connection
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}