//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int sockfd, newsockfd, n;
    socklen_t clilen;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    clilen = sizeof(cliaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (newsockfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read the message from the client
    n = read(newsockfd, buffer, MAXLINE);
    if (n == -1) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    // Print the message from the client
    printf("Message from client: %s\n", buffer);

    // Write a message to the client
    n = write(newsockfd, "Hello from server", strlen("Hello from server"));
    if (n == -1) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}