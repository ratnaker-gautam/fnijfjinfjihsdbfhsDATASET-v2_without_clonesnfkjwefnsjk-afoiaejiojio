//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (connfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read the request from the client
    char request[1024];
    memset(request, 0, sizeof(request));
    int n = read(connfd, request, sizeof(request));
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(protocol, "HTTP/1.1") != 0) {
        // Send a 400 Bad Request response
        char response[] = "HTTP/1.1 400 Bad Request\r\n\r\n";
        write(connfd, response, strlen(response));
        close(connfd);
        exit(EXIT_FAILURE);
    }

    // Check if the path is valid
    if (strcmp(path, "/") != 0 && strcmp(path, "/index.html") != 0) {
        // Send a 404 Not Found response
        char response[] = "HTTP/1.1 404 Not Found\r\n\r\n";
        write(connfd, response, strlen(response));
        close(connfd);
        exit(EXIT_FAILURE);
    }

    // Send a 200 OK response
    char response[] = "HTTP/1.1 200 OK\r\n\r\n<!DOCTYPE html><html><body><h1>Welcome to my website!</h1></body></html>";
    write(connfd, response, strlen(response));

    // Close the connection
    close(connfd);

    return 0;
}