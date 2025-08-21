//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PROXY_PORT 8080
#define MAX_CONNECTIONS 10

#pragma pack(1)
typedef struct {
    char method[10];
    char uri[256];
    char version[10];
} HTTPRequest;

typedef struct {
    char version[10];
    int status_code;
    char status_message[256];
    char headers[1024];
    char body[1024];
} HTTPResponse;

#pragma pack()

int main() {
    int listenfd, connfd, n;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;

    // Create a listening socket
    if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        exit(1);
    }

    // Bind the socket to the listening port
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PROXY_PORT);
    if (bind(listenfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listenfd, MAX_CONNECTIONS) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections and handle them in a loop
    while (1) {
        clilen = sizeof(cliaddr);
        if ((connfd = accept(listenfd, (struct sockaddr *) &cliaddr, &clilen)) == -1) {
            perror("accept");
            continue;
        }

        // Read the HTTP request from the client
        HTTPRequest request;
        if ((n = read(connfd, &request, sizeof(request))) == -1) {
            perror("read");
            close(connfd);
            continue;
        }

        // Parse the HTTP request
        char *method = request.method;
        char *uri = request.uri;
        char *version = request.version;

        // Check if the request is a GET request
        if (strcmp(method, "GET") != 0) {
            // Send a 405 Method Not Allowed response
            HTTPResponse response;
            strcpy(response.version, "HTTP/1.1");
            response.status_code = 405;
            strcpy(response.status_message, "Method Not Allowed");
            strcpy(response.headers, "Content-Length: 0\r\n\r\n");
            if (write(connfd, &response, sizeof(response)) == -1) {
                perror("write");
            }
            close(connfd);
            continue;
        }

        // Extract the hostname and port from the URI
        char *hostname = strtok(uri, ":");
        char *port = strtok(NULL, ":");
        if (port == NULL) {
            port = "80";
        }

        // Create a socket to connect to the destination server
        int destfd;
        if ((destfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            perror("socket");
            close(connfd);
            continue;
        }

        // Set the destination server's address and port
        struct hostent *host = gethostbyname(hostname);
        if (host == NULL) {
            perror("gethostbyname");
            close(connfd);
            close(destfd);
            continue;
        }
        struct sockaddr_in destaddr;
        bzero(&destaddr, sizeof(destaddr));
        destaddr.sin_family = AF_INET;
        destaddr.sin_addr.s_addr = *((unsigned long *) host->h_addr);
        destaddr.sin_port = htons(atoi(port));

        // Connect to the destination server
        if (connect(destfd, (struct sockaddr *) &destaddr, sizeof(destaddr)) == -1) {
            perror("connect");
            close(connfd);
            close(destfd);
            continue;
        }

        // Send the HTTP request to the destination server
        if (write(destfd, &request, sizeof(request)) == -1) {
            perror("write");
            close(connfd);
            close(destfd);
            continue;
        }

        // Read the HTTP response from the destination server
        HTTPResponse response;
        if ((n = read(destfd, &response, sizeof(response))) == -1) {
            perror("read");
            close(connfd);
            close(destfd);
            continue;
        }

        // Send the HTTP response to the client
        if (write(connfd, &response, sizeof(response)) == -1) {
            perror("write");
            close(connfd);
            close(destfd);
            continue;
        }

        // Close the connections
        close(connfd);
        close(destfd);
    }

    // Close the listening socket
    close(listenfd);

    return 0;
}