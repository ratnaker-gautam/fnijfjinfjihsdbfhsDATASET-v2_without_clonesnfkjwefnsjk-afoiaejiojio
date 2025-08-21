//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define HTTP_PORT 80
#define PROXY_PORT 8080

int main() {
    int listenfd, connfd, clientlen;
    struct sockaddr_in servaddr, clientaddr;

    // Create a TCP socket for listening
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the proxy port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PROXY_PORT);
    if (bind(listenfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(listenfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a new connection from a client
        clientlen = sizeof(clientaddr);
        connfd = accept(listenfd, (struct sockaddr*)&clientaddr, &clientlen);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Create a child process to handle the connection
        pid_t childpid = fork();
        if (childpid == 0) {
            // Child process: handle the connection

            // Get the request from the client
            char request[1024];
            int n = read(connfd, request, sizeof(request));
            if (n == -1) {
                perror("read");
                exit(EXIT_FAILURE);
            }

            // Parse the request
            char method[10], path[1024], host[1024];
            sscanf(request, "%s %s %s", method, path, host);

            // Connect to the destination server
            int sockfd = socket(AF_INET, SOCK_STREAM, 0);
            if (sockfd == -1) {
                perror("socket");
                exit(EXIT_FAILURE);
            }

            struct hostent *server = gethostbyname(host);
            if (server == NULL) {
                perror("gethostbyname");
                exit(EXIT_FAILURE);
            }

            struct sockaddr_in serveraddr;
            memset(&serveraddr, 0, sizeof(serveraddr));
            serveraddr.sin_family = AF_INET;
            serveraddr.sin_addr = *(struct in_addr*)server->h_addr;
            serveraddr.sin_port = htons(HTTP_PORT);

            if (connect(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) == -1) {
                perror("connect");
                exit(EXIT_FAILURE);
            }

            // Send the request to the destination server
            write(sockfd, request, n);

            // Read the response from the destination server
            char response[1024];
            while ((n = read(sockfd, response, sizeof(response)))) {
                // Send the response to the client
                write(connfd, response, n);
            }

            // Close the connection to the destination server
            close(sockfd);

            // Close the connection to the client
            close(connfd);

            exit(EXIT_SUCCESS);
        } else {
            // Parent process: continue listening for new connections
            close(connfd);
        }
    }

    // Close the listening socket
    close(listenfd);

    return 0;
}