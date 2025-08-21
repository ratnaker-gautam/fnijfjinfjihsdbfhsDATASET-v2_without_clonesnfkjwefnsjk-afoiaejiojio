//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>

// A simple HTTP server that listens on port 8080 and serves static files from the "htdocs" directory.
int main() {
    // Create a socket for listening for incoming connections.
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        return 1;
    }

    // Set up the socket address structure for the server.
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address.
    if (bind(listenfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Start listening for incoming connections.
    if (listen(listenfd, 5) < 0) {
        perror("listen");
        return 1;
    }

    // Main loop: accept incoming connections and serve requests.
    while (1) {
        // Accept an incoming connection.
        int connfd = accept(listenfd, NULL, NULL);
        if (connfd < 0) {
            perror("accept");
            continue;
        }

        // Read the request from the client.
        char request[1024];
        ssize_t nread = read(connfd, request, sizeof(request) - 1);
        if (nread < 0) {
            perror("read");
            close(connfd);
            continue;
        }

        // Parse the request.
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid.
        if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            // Send a 400 Bad Request response.
            char response[] = "HTTP/1.1 400 Bad Request\r\n\r\n";
            write(connfd, response, strlen(response));
            close(connfd);
            continue;
        }

        // Serve the requested file.
        char filepath[1024];
        snprintf(filepath, sizeof(filepath), "htdocs%s", path);
        FILE *fp = fopen(filepath, "r");
        if (fp == NULL) {
            // Send a 404 Not Found response.
            char response[] = "HTTP/1.1 404 Not Found\r\n\r\n";
            write(connfd, response, strlen(response));
            close(connfd);
            continue;
        }

        // Send the file contents to the client.
        char buffer[1024];
        while (fread(buffer, 1, sizeof(buffer), fp) > 0) {
            write(connfd, buffer, strlen(buffer));
        }

        // Close the file and the connection.
        fclose(fp);
        close(connfd);
    }

    // Close the listening socket.
    close(listenfd);

    return 0;
}