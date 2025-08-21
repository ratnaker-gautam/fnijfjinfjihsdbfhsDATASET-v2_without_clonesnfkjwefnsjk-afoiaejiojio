//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    while (1) {
        struct sockaddr_in cliaddr;
        socklen_t clilen = sizeof(cliaddr);
        int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Handle the request
        char buf[1024];
        int n = read(connfd, buf, sizeof(buf));
        if (n == -1) {
            perror("read");
            continue;
        }

        // Parse the request
        char *method = strtok(buf, " ");
        char *uri = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Generate the response
        char response[1024];
        sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><head><title>Hello World!</title></head><body><h1>Hello World!</h1></body></html>");

        // Send the response
        n = write(connfd, response, strlen(response));
        if (n == -1) {
            perror("write");
            continue;
        }

        // Close the connection
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}