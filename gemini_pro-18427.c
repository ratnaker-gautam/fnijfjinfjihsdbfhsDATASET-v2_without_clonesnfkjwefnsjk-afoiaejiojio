//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LINE 1024

// Error handling function
void error(char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error creating socket");
    }

    // Set up the server address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        error("Error binding socket");
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        error("Error listening for connections");
    }

    // Accept incoming connections
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    int connfd;
    while ((connfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen)) >= 0) {
        // Print the client's IP address and port
        printf("Connection from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        // Read the client's request
        char buffer[MAX_LINE];
        memset(buffer, 0, sizeof(buffer));
        int n = read(connfd, buffer, MAX_LINE);
        if (n < 0) {
            error("Error reading from client");
        }

        // Process the client's request
        // ...

        // Send a response to the client
        char response[] = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<html><body><h1>Hello, world!</h1></body></html>\n";
        n = write(connfd, response, strlen(response));
        if (n < 0) {
            error("Error writing to client");
        }

        // Close the connection
        close(connfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}