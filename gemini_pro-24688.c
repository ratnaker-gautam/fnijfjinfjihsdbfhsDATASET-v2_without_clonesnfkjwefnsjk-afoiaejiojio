//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 80
#define BUFSIZE 1024

int main() {
    int sockfd, newsockfd, n;
    char buffer[BUFSIZE];

    // create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // set the socket options
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // bind the socket to the port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // listen for connections
    listen(sockfd, 5);

    // accept a connection
    newsockfd = accept(sockfd, (struct sockaddr *) NULL, NULL);
    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    // read the request
    bzero(buffer, BUFSIZE);
    n = read(newsockfd, buffer, BUFSIZE - 1);
    if (n < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    // parse the request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // check the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(path, "/") != 0 || strcmp(version, "HTTP/1.1") != 0) {
        // send a 400 Bad Request response
        char *response = "HTTP/1.1 400 Bad Request\r\nContent-Type: text/html\r\nContent-Length: 11\r\n\r\nBad Request";
        n = write(newsockfd, response, strlen(response));
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }
        close(newsockfd);
        return 1;
    }

    // send a 200 OK response
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 12\r\n\r\nHello World!";
    n = write(newsockfd, response, strlen(response));
    if (n < 0) {
        perror("ERROR writing to socket");
        exit(1);
    }

    // close the connection
    close(newsockfd);

    return 0;
}