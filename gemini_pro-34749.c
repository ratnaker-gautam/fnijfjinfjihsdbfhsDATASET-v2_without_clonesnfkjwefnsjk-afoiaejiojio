//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main() {
    // Create a listening socket on port 8080
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("Error creating listening socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    // Bind the listening socket to the address
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding listening socket");
        return EXIT_FAILURE;
    }

    // Start listening for connections
    if (listen(listenfd, 10) < 0) {
        perror("Error listening on socket");
        return EXIT_FAILURE;
    }

    while (1) {
        // Accept a new connection
        int connfd = accept(listenfd, NULL, NULL);
        if (connfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Read the request from the client
        char buf[BUF_SIZE];
        int bytes_read = recv(connfd, buf, BUF_SIZE, 0);
        if (bytes_read < 0) {
            perror("Error receiving request");
            close(connfd);
            continue;
        }

        // Parse the request and get the target URL
        char *url_start = strstr(buf, "GET /");
        if (!url_start) {
            // Invalid request
            close(connfd);
            continue;
        }

        char *url_end = strstr(url_start, " HTTP/1.1");
        if (!url_end) {
            // Invalid request
            close(connfd);
            continue;
        }

        // Extract the URL
        char url[BUF_SIZE];
        strncpy(url, url_start + 4, url_end - url_start - 4);
        url[url_end - url_start - 4] = '\0';

        // Create a socket to connect to the target server
        int targetfd = socket(AF_INET, SOCK_STREAM, 0);
        if (targetfd < 0) {
            perror("Error creating target socket");
            close(connfd);
            continue;
        }

        // Parse the target URL and get the hostname and port
        struct hostent *host = gethostbyname(url);
        if (!host) {
            // Could not resolve hostname
            close(targetfd);
            close(connfd);
            continue;
        }

        struct sockaddr_in target_addr;
        memset(&target_addr, 0, sizeof(target_addr));
        target_addr.sin_family = AF_INET;
        memcpy(&target_addr.sin_addr, host->h_addr_list[0], host->h_length);
        target_addr.sin_port = htons(80);

        // Connect to the target server
        if (connect(targetfd, (struct sockaddr *)&target_addr, sizeof(target_addr)) < 0) {
            perror("Error connecting to target server");
            close(targetfd);
            close(connfd);
            continue;
        }

        // Forward the request to the target server
        if (send(targetfd, buf, bytes_read, 0) < 0) {
            perror("Error sending request to target server");
            close(targetfd);
            close(connfd);
            continue;
        }

        // Read the response from the target server
        char target_buf[BUF_SIZE];
        int target_bytes_read;
        while ((target_bytes_read = recv(targetfd, target_buf, BUF_SIZE, 0)) > 0) {
            // Forward the response to the client
            if (send(connfd, target_buf, target_bytes_read, 0) < 0) {
                perror("Error sending response to client");
                close(targetfd);
                close(connfd);
                break;
            }
        }

        // Close the connections
        close(targetfd);
        close(connfd);
    }

    // Close the listening socket
    close(listenfd);

    return EXIT_SUCCESS;
}