//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 80
#define BUFSIZE 1024

int main() {
    int sockfd, clientfd;
    struct sockaddr_in servaddr, clientaddr;
    socklen_t len;
    char buf[BUFSIZE];

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        len = sizeof(clientaddr);
        clientfd = accept(sockfd, (struct sockaddr *)&clientaddr, &len);
        if (clientfd < 0) {
            perror("accept");
            continue;
        }

        // Read the HTTP request
        memset(buf, 0, BUFSIZE);
        if (read(clientfd, buf, BUFSIZE) < 0) {
            perror("read");
            close(clientfd);
            continue;
        }

        // Parse the HTTP request
        char *method = strtok(buf, " ");
        char *uri = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Send the HTTP response
        memset(buf, 0, BUFSIZE);
        sprintf(buf, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, World!</h1>");
        if (write(clientfd, buf, strlen(buf)) < 0) {
            perror("write");
            close(clientfd);
            continue;
        }

        // Close the client connection
        close(clientfd);
    }

    // Close the server socket
    close(sockfd);

    return 0;
}