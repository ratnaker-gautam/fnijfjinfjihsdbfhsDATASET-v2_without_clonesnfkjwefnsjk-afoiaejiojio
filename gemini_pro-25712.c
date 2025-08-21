//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>


void handle_client(int sockfd) {
    char buffer[1024];
    int n;

    // Read the request from the client
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("Error reading from socket");
        return;
    }

    // Parse the request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0) {
        // Send a 405 Method Not Allowed response
        dprintf(sockfd, "HTTP/1.1 405 Method Not Allowed\r\n\r\n");
        return;
    }
    if (strcmp(version, "HTTP/1.1") != 0) {
        // Send a 505 HTTP Version Not Supported response
        dprintf(sockfd, "HTTP/1.1 505 HTTP Version Not Supported\r\n\r\n");
        return;
    }

    // Send a 200 OK response
    dprintf(sockfd, "HTTP/1.1 200 OK\r\n\r\n");

    // Send the requested file
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        // Send a 404 Not Found response
        dprintf(sockfd, "HTTP/1.1 404 Not Found\r\n\r\n");
        return;
    }
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        write(sockfd, buffer, n);
    }
    fclose(fp);
}


int main(int argc, char **argv) {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set the socket options
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Bind the socket to a port
    portno = 8080;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket to port");
        return 1;
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Handle the client
        handle_client(newsockfd);

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}