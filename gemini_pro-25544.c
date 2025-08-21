//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {

    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Could not create socket");
        return 1;
    }

    // Bind the socket to the port.
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("Could not bind socket");
        return 1;
    }

    // Listen for connections.
    if (listen(sockfd, 5) == -1) {
        perror("Could not listen");
        return 1;
    }

    // Accept a connection.
    int newsockfd;
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (newsockfd == -1) {
        perror("Could not accept connection");
        return 1;
    }

    // Read the request from the client.
    char request[1024];
    int nread = read(newsockfd, request, sizeof(request) - 1);
    if (nread == -1) {
        perror("Could not read request");
        return 1;
    }

    // Parse the request.
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Print the request.
    printf("Received request:\n\n");
    printf("Method: %s\n", method);
    printf("Path: %s\n", path);
    printf("Version: %s\n", version);

    // Send a response to the client.
    char response[1024];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>");
    int nwrite = write(newsockfd, response, strlen(response));
    if (nwrite == -1) {
        perror("Could not write response");
        return 1;
    }

    // Close the connection with the client.
    close(newsockfd);

    // Close the socket.
    close(sockfd);

    return 0;
}