//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];
    int n, i;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 10);

    // Accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data
    n = read(newsockfd, buffer, 1024);
    if (n < 0) {
        perror("Error receiving data");
        exit(1);
    }

    // Print data
    for (i = 0; i < n; i++) {
        printf("%c", buffer[i]);
    }

    // Send data
    write(newsockfd, buffer, n);

    // Close the connection
    close(newsockfd);

    return 0;
}