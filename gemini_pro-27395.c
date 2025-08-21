//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUFSIZE 4096

int main() {
    // Create a socket to listen for incoming connections.
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address and port.
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(listenfd, 10) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection.
    int connfd = accept(listenfd, NULL, NULL);
    if (connfd == -1) {
        perror("accept");
        exit(1);
    }

    // Read the request from the client.
    char buf[BUFSIZE];
    int n = read(connfd, buf, BUFSIZE);
    if (n == -1) {
        perror("read");
        exit(1);
    }

    // Parse the request.
    char *method = strtok(buf, " ");
    char *uri = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Print the request.
    printf("Request:\n");
    printf("Method: %s\n", method);
    printf("URI: %s\n", uri);
    printf("Version: %s\n", version);

    // Send a response to the client.
    char response[] = "HTTP/1.1 200 OK\r\nContent-Length: 11\r\n\r\nHello world";
    n = write(connfd, response, strlen(response));
    if (n == -1) {
        perror("write");
        exit(1);
    }

    // Close the connection.
    close(connfd);
    close(listenfd);

    return 0;
}