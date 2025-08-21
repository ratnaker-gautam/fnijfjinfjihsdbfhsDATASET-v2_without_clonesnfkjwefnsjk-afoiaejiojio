//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    // Create a listening socket
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        return 1;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(listenfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(listenfd, 5) == -1) {
        perror("listen");
        return 1;
    }

    while (1) {
        // Accept an incoming connection
        int connfd = accept(listenfd, NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Read the request from the client
        char buffer[MAX_BUFFER_SIZE];
        int n = read(connfd, buffer, MAX_BUFFER_SIZE);
        if (n == -1) {
            perror("read");
            close(connfd);
            continue;
        }

        // Parse the request
        char *method = strtok(buffer, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check the method
        if (strcmp(method, "GET") != 0) {
            // Send a 405 Method Not Allowed response
            char response[] = "HTTP/1.1 405 Method Not Allowed\r\n\r\n";
            write(connfd, response, strlen(response));
            close(connfd);
            continue;
        }

        // Check the path
        if (strcmp(path, "/") == 0) {
            path = "/index.html";
        }

        // Open the file
        FILE *file = fopen(path, "r");
        if (file == NULL) {
            // Send a 404 Not Found response
            char response[] = "HTTP/1.1 404 Not Found\r\n\r\n";
            write(connfd, response, strlen(response));
            close(connfd);
            continue;
        }

        // Send the file to the client
        char line[MAX_BUFFER_SIZE];
        while (fgets(line, MAX_BUFFER_SIZE, file)) {
            write(connfd, line, strlen(line));
        }
        fclose(file);

        // Close the connection
        close(connfd);
    }

    // Close the listening socket
    close(listenfd);

    return 0;
}