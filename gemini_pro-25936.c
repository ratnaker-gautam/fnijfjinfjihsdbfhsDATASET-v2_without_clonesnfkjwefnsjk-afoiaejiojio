//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main() {
    // Create a socket that will listen for incoming connections.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server's address and port.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server's address and port.
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(sockfd, 10) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection.
    int connfd = accept(sockfd, NULL, NULL);
    if (connfd < 0) {
        perror("accept");
        exit(1);
    }

    // Read the request from the client.
    char buf[MAX_BUF_SIZE];
    int n = read(connfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        exit(1);
    }

    // Check if the request is valid.
    if (strncmp(buf, "GET /", 5) != 0) {
        write(connfd, "HTTP/1.1 400 Bad Request\r\n\r\n", 29);
        close(connfd);
        exit(1);
    }

    // Send the response to the client.
    char *response = "HTTP/1.1 200 OK\r\n\r\nHello, world!\r\n";
    n = write(connfd, response, strlen(response));
    if (n < 0) {
        perror("write");
        exit(1);
    }

    // Close the connection.
    close(connfd);
    close(sockfd);
    return 0;
}