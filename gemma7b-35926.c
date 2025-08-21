//Gemma-7B DATASET v1.0 Category: Building a HTTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, clientlen, n;
    char buffer[1024];
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    n = read(newsockfd, buffer, 1024);
    if (n < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    printf("Received: %s\n", buffer);

    write(newsockfd, buffer, n);
    close(newsockfd);

    return 0;
}