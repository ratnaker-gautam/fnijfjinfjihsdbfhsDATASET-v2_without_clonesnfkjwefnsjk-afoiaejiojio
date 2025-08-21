//GEMINI-pro DATASET v1.0 Category: Networking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen on the socket
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Accept a connection
    int connfd;
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr);
    if ((connfd = accept(sockfd, (struct sockaddr*)&cliaddr, &len)) < 0) {
        perror("accept");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Read the request from the client
    char request[1024];
    if (read(connfd, request, sizeof(request)) < 0) {
        perror("read");
        close(sockfd);
        close(connfd);
        return EXIT_FAILURE;
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Create a response
    char response[1024];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>");

    // Send the response to the client
    if (write(connfd, response, strlen(response)) < 0) {
        perror("write");
        close(sockfd);
        close(connfd);
        return EXIT_FAILURE;
    }

    // Close the connection
    close(connfd);
    close(sockfd);

    return EXIT_SUCCESS;
}