//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Define the socket descriptors
    int listenfd, connfd;

    // Create a socket for listening
    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listenfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    while (1) {
        // Accept a connection
        if ((connfd = accept(listenfd, (struct sockaddr *)NULL, NULL)) < 0) {
            perror("accept");
            continue;
        }

        // Read the request from the client
        char request[1024];
        int nread = read(connfd, request, sizeof(request));
        if (nread < 0) {
            perror("read");
            close(connfd);
            continue;
        }

        // Parse the request
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Check if the request is valid
        if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
            // Send a 400 Bad Request response
            char response[] = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
            write(connfd, response, strlen(response));
            close(connfd);
            continue;
        }

        // Check if the path is valid
        char *valid_paths[] = {"/", "/index.html", "/about.html", "/contact.html"};
        int num_valid_paths = sizeof(valid_paths) / sizeof(char *);
        int path_found = 0;
        for (int i = 0; i < num_valid_paths; i++) {
            if (strcmp(path, valid_paths[i]) == 0) {
                path_found = 1;
                break;
            }
        }

        if (!path_found) {
            // Send a 404 Not Found response
            char response[] = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
            write(connfd, response, strlen(response));
            close(connfd);
            continue;
        }

        // Send a 200 OK response
        char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 0\r\n\r\n";
        write(connfd, response, strlen(response));
        close(connfd);
    }

    return 0;
}