//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
    // Create the socket, bind to the address, listen for connections.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    // Loop until the client closes the connection.
    int clientfd;
    while ((clientfd = accept(sockfd, NULL, NULL)) >= 0) {
        // Read the HTTP request from the client.
        char buf[BUF_SIZE];
        if (read(clientfd, buf, BUF_SIZE) < 0) {
            perror("read");
            close(clientfd);
            continue;
        }

        // Parse the HTTP request.
        char *method = strtok(buf, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid.
        if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            close(clientfd);
            continue;
        }

        // Send the HTTP response to the client.
        char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>";
        if (write(clientfd, response, strlen(response)) < 0) {
            perror("write");
            close(clientfd);
            continue;
        }

        // Close the client connection.
        close(clientfd);
    }

    // Close the server socket.
    close(sockfd);

    return 0;
}