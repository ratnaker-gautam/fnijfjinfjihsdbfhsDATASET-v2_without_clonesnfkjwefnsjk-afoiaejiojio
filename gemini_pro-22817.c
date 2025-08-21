//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    // Introspection: What am I doing here?
    printf("I am a simple socket programming example program.\n");
    // Introspection: What are my responsibilities?
    printf("My responsibilities are to create a socket, bind it to an address, and listen for incoming connections.\n");

    // Introspection: How do I create a socket?
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Introspection: How do I bind the socket to an address?
    struct sockaddr_in serv_addr;
    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(5000);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Introspection: How do I listen for incoming connections?
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Introspection: What do I do when a connection is received?
    int newsockfd;
    socklen_t clilen;
    struct sockaddr_in cli_addr;

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Introspection: How do I handle the incoming connection?
        char buffer[256];
        bzero(buffer, sizeof(buffer));

        if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);

        if (write(newsockfd, "Hello, world!", strlen("Hello, world!") + 1) < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}