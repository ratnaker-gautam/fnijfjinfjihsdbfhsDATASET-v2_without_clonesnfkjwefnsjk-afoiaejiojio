//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 5
#define MAX_BUFFER_SIZE 1024

int main() {
    // Create a socket for listening
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to an address and port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    if (bind(listenfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Start listening for connections
    if (listen(listenfd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept connections and process them
    while (1) {
        int connfd = accept(listenfd, NULL, NULL);
        if (connfd < 0) {
            perror("accept");
            continue;
        }

        // Read the request from the client
        char buffer[MAX_BUFFER_SIZE];
        memset(buffer, 0, MAX_BUFFER_SIZE);
        if (read(connfd, buffer, MAX_BUFFER_SIZE) < 0) {
            perror("read");
            close(connfd);
            continue;
        }

        // Check if the request is valid
        if (strcmp(buffer, "GET / HTTP/1.1\r\n") != 0) {
            // Invalid request, send a 404 error
            const char* response = "HTTP/1.1 404 Not Found\r\n\r\n";
            if (write(connfd, response, strlen(response)) < 0) {
                perror("write");
            }
            close(connfd);
            continue;
        }

        // Valid request, send a 200 OK response
        const char* response = "HTTP/1.1 200 OK\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>\r\n";
        if (write(connfd, response, strlen(response)) < 0) {
            perror("write");
        }
        close(connfd);
    }

    // Close the listening socket
    close(listenfd);

    return 0;
}