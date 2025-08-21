//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netdb.h>

#define PORT 8888

int main() {
    int sockfd, newsockfd, clientfd;
    struct sockaddr_in client_addr, server_addr;
    char buffer[4096];

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        clientfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
        if (clientfd < 0) {
            perror("Error creating client socket");
            close(newsockfd);
            continue;
        }

        ioctl(sockfd, FIONBIO, 0);
        write(clientfd, buffer, read(newsockfd, buffer, 4096));
        close(clientfd);
        close(newsockfd);
    }

    return 0;
}