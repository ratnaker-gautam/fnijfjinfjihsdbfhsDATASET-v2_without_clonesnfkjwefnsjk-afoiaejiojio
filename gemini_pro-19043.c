//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int sockfd, newsockfd, clilen;
    char buffer[MAXLINE];
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Main loop
    while (1) {
        // Accept incoming connections
        clilen = sizeof(cliaddr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
        if (newsockfd == -1) {
            perror("accept");
            continue;
        }

        // Read the message from the client
        bzero(buffer, MAXLINE);
        if (read(newsockfd, buffer, MAXLINE) == -1) {
            perror("read");
            close(newsockfd);
            continue;
        }

        // Print the message to the console
        printf("Received message: %s\n", buffer);

        // Write the message back to the client
        if (write(newsockfd, buffer, strlen(buffer)) == -1) {
            perror("write");
            close(newsockfd);
            continue;
        }

        // Close the connection
        close(newsockfd);
    }

    return 0;
}