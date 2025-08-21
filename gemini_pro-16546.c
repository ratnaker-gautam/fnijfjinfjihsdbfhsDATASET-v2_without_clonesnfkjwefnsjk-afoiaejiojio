//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];
    int addrlen = sizeof(cliaddr);

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the port
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr*)&cliaddr, &addrlen);
    if (newsockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read data from the client
    valread = read(newsockfd, buffer, 1024);
    if (valread < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    // Print the data received from the client
    printf("%s", buffer);

    // Send data back to the client
    char *hello = "Hello from server";
    if (write(newsockfd, hello, strlen(hello)) < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}