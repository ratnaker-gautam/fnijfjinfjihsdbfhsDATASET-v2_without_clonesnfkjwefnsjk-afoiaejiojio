//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: distributed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// function prototypes
void handle_request(int socket_fd, char* request_line, char* method, char* path, char* version);
void proxy_request(int socket_fd, char* request_line, char* method, char* path, char* version);
void handle_client(int socket_fd);
void handle_server(int socket_fd);

int main() {
    // create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // create server socket
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // create server socket address structure
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // bind server socket
    if (bind(server_sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // listen on server socket
    if (listen(server_sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Proxy server is running...\n");

    while (1) {
        // accept client connection
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sockfd = accept(server_sockfd, (struct sockaddr*)&client_addr, &client_len);
        if (client_sockfd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // handle client connection
        handle_client(client_sockfd);
    }

    return 0;
}

void handle_client(int socket_fd) {
    // get client request line
    char request_line[1024];
    recv(socket_fd, request_line, sizeof(request_line), 0);

    // extract method, path, and version from request line
    char* method = strtok(request_line, " ");
    char* path = strtok(NULL, " ");
    char* version = strtok(NULL, "\r\n");

    // proxy request to server
    proxy_request(socket_fd, request_line, method, path, version);

    // close client socket
    close(socket_fd);
}

void proxy_request(int socket_fd, char* request_line, char* method, char* path, char* version) {
    // connect to server
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(server_sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // send request to server
    send(server_sockfd, request_line, strlen(request_line), 0);

    // receive response from server
    char response[1024];
    recv(server_sockfd, response, sizeof(response), 0);

    // send response to client
    send(socket_fd, response, strlen(response), 0);

    // close server socket
    close(server_sockfd);
}

void handle_server(int socket_fd) {
    // get server request line
    char request_line[1024];
    recv(socket_fd, request_line, sizeof(request_line), 0);

    // extract method, path, and version from request line
    char* method = strtok(request_line, " ");
    char* path = strtok(NULL, " ");
    char* version = strtok(NULL, "\r\n");

    // handle server request
    if (strcmp(method, "CONNECT") == 0) {
        // create client socket
        int client_sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sockfd == -1) {
            perror("socket");
            exit(EXIT_FAILURE);
        }

        // create client socket address structure
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = inet_addr(path);
        client_addr.sin_port = htons(80);

        // connect client socket to server
        if (connect(client_sockfd, (struct sockaddr*)&client_addr, sizeof(client_addr)) == -1) {
            perror("connect");
            exit(EXIT_FAILURE);
        }

        // proxy connection
        handle_client(client_sockfd);
    } else {
        // proxy request to client
        proxy_request(socket_fd, request_line, method, path, version);
    }

    // close server socket
    close(socket_fd);
}