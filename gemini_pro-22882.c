//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>

int main(int argc, char **argv) {
    int port = 8080;                             // Our well-known port
    int listenfd;                               // Our socket for listening
    int connfd;                               // Our socket for the client connection
    struct sockaddr_in servaddr;                // Our server's address
    struct sockaddr_in cliaddr;                // Our client's address
    socklen_t clilen = sizeof(cliaddr);        // Length of our client's address
    char buf[4096];                               // Buffer for incoming data

    // Create our listening socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("socket");
        return 1;
    }

    // Set up our server's address
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(port);

    // Bind our socket to our address
    if (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return 1;
    }

    // Start listening for connections
    if (listen(listenfd, 5) < 0) {
        perror("listen");
        return 1;
    }

    // Main loop: accept connections and handle them
    while (1) {
        // Accept a connection
        connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &clilen);
        if (connfd < 0) {
            perror("accept");
            continue;
        }

        // Read the client's request
        int n = read(connfd, buf, sizeof(buf) - 1);
        if (n < 0) {
            perror("read");
            close(connfd);
            continue;
        }

        // Parse the client's request
        char *host = NULL;
        char *path = NULL;
        char *port_str = NULL;
        char *end = NULL;

        // Get the host
        host = strtok(buf, " ");
        if (host == NULL) {
            dprintf(connfd, "HTTP/1.1 400 Bad Request\r\n\r\n");
            close(connfd);
            continue;
        }

        // Get the path
        path = strtok(NULL, " ");
        if (path == NULL) {
            dprintf(connfd, "HTTP/1.1 400 Bad Request\r\n\r\n");
            close(connfd);
            continue;
        }

        // Get the port
        port_str = strtok(NULL, " ");
        if (port_str == NULL) {
            port_str = "80";
        }

        // Parse the port
        port = strtol(port_str, &end, 10);
        if (*end != '\0') {
            dprintf(connfd, "HTTP/1.1 400 Bad Request\r\n\r\n");
            close(connfd);
            continue;
        }

        // Connect to the host
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0) {
            perror("socket");
            dprintf(connfd, "HTTP/1.1 500 Internal Server Error\r\n\r\n");
            close(connfd);
            continue;
        }

        struct sockaddr_in hostaddr;
        bzero(&hostaddr, sizeof(hostaddr));
        hostaddr.sin_family = AF_INET;
        hostaddr.sin_port = htons(port);

        struct hostent *he = gethostbyname(host);
        if (he == NULL) {
            dprintf(connfd, "HTTP/1.1 404 Not Found\r\n\r\n");
            close(sockfd);
            close(connfd);
            continue;
        }

        memcpy(&hostaddr.sin_addr, he->h_addr, he->h_length);

        if (connect(sockfd, (struct sockaddr *) &hostaddr, sizeof(hostaddr)) < 0) {
            perror("connect");
            dprintf(connfd, "HTTP/1.1 500 Internal Server Error\r\n\r\n");
            close(sockfd);
            close(connfd);
            continue;
        }

        // Send the client's request to the host
        if (write(sockfd, buf, n) < 0) {
            perror("write");
            close(sockfd);
            close(connfd);
            continue;
        }

        // Read the host's response
        while (1) {
            n = read(sockfd, buf, sizeof(buf) - 1);
            if (n < 0) {
                perror("read");
                close(sockfd);
                close(connfd);
                break;
            }

            // Write the host's response to the client
            if (write(connfd, buf, n) < 0) {
                perror("write");
                close(sockfd);
                close(connfd);
                break;
            }
        }

        // Close the connection to the host
        close(sockfd);

        // Close the connection to the client
        close(connfd);
    }

    // Close our listening socket
    close(listenfd);

    return 0;
}