//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

// define the maximum size of the request and response buffers
#define BUF_SIZE 1024

// define the default port for the proxy server
#define PORT 8080

// create a socket for the proxy server
int create_socket() {
    int sockfd;
    struct sockaddr_in servaddr;

    // create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // set the socket options
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int));

    // bind the socket to the default port
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // listen for connections on the socket
    if (listen(sockfd, 10) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    return sockfd;
}

// handle a client request
void handle_request(int sockfd) {
    // create a buffer for the request
    char request[BUF_SIZE];

    // read the request from the client
    ssize_t bytes_read = read(sockfd, request, BUF_SIZE);
    if (bytes_read == -1) {
        perror("read");
        close(sockfd);
        return;
    }

    // parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *host = strtok(NULL, "\r\n");

    // check if the request is valid
    if (strcmp(method, "GET") != 0 || path == NULL || host == NULL) {
        close(sockfd);
        return;
    }

    // create a socket to the remote server
    int dst_sockfd;
    struct hostent *server;
    server = gethostbyname(host);
    if (server == NULL) {
        close(sockfd);
        return;
    }

    struct sockaddr_in dst_addr;
    memset(&dst_addr, 0, sizeof(dst_addr));
    dst_addr.sin_family = AF_INET;
    memcpy(&dst_addr.sin_addr.s_addr, server->h_addr, server->h_length);
    dst_addr.sin_port = htons(80);

    dst_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (dst_sockfd == -1) {
        close(sockfd);
        return;
    }

    if (connect(dst_sockfd, (struct sockaddr *)&dst_addr, sizeof(dst_addr)) == -1) {
        close(sockfd);
        close(dst_sockfd);
        return;
    }

    // send the request to the remote server
    if (write(dst_sockfd, request, bytes_read) == -1) {
        perror("write");
        close(sockfd);
        close(dst_sockfd);
        return;
    }

    // create a buffer for the response
    char response[BUF_SIZE];

    // read the response from the remote server
    ssize_t bytes_written;
    do {
        bytes_written = read(dst_sockfd, response, BUF_SIZE);
        if (bytes_written == -1) {
            perror("read");
            close(sockfd);
            close(dst_sockfd);
            return;
        }

        // write the response to the client
        if (write(sockfd, response, bytes_written) == -1) {
            perror("write");
            close(sockfd);
            close(dst_sockfd);
            return;
        }
    } while (bytes_written > 0);

    // close the sockets
    close(sockfd);
    close(dst_sockfd);
}

int main() {
    // create the socket for the proxy server
    int sockfd = create_socket();

    // handle client requests
    while (1) {
        // accept a client connection
        int clientfd;
        struct sockaddr_in cliaddr;
        socklen_t clilen = sizeof(cliaddr);
        clientfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (clientfd == -1) {
            perror("accept");
            continue;
        }

        // fork a child process to handle the client request
        int pid = fork();
        if (pid == 0) {
            // child process
            close(sockfd);
            handle_request(clientfd);
            exit(EXIT_SUCCESS);
        } else {
            // parent process
            close(clientfd);
        }
    }

    // close the socket for the proxy server
    close(sockfd);

    return EXIT_SUCCESS;
}