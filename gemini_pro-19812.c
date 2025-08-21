//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char** argv) {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("Error listening on socket");
        exit(1);
    }

    // Accept a connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("Error accepting connection");
        exit(1);
    }

    // Read the request
    char request[4096];
    int num_bytes_read = read(client_sockfd, request, sizeof(request));
    if (num_bytes_read == -1) {
        perror("Error reading request");
        exit(1);
    }

    // Parse the request
    char* method = strtok(request, " ");
    char* path = strtok(NULL, " ");
    char* http_version = strtok(NULL, "\r\n");

    // Create a response
    char response[4096];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, World!</h1>");

    // Send the response
    int num_bytes_sent = send(client_sockfd, response, strlen(response), 0);
    if (num_bytes_sent == -1) {
        perror("Error sending response");
        exit(1);
    }

    // Close the connection
    close(client_sockfd);

    // Close the socket
    close(sockfd);

    return 0;
}