//GEMINI-pro DATASET v1.0 Category: Networking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A simple echo server using TCP sockets

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address and port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    int connfd = accept(sockfd, (struct sockaddr*)&cliaddr, &clilen);
    if (connfd < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client
    char buffer[1024];
    int n;
    while ((n = read(connfd, buffer, sizeof(buffer))) > 0) {
        // Write the data back to the client
        if (write(connfd, buffer, n) < 0) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    // Close the connection
    close(connfd);
    close(sockfd);

    return EXIT_SUCCESS;
}