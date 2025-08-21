//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFSIZE 1024

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[BUFSIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    /* Create a socket. */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    /* Set up the address structure for the server. */
    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    /* Bind the socket to the address structure. */
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    /* Start listening for connections. */
    listen(sockfd, 5);

    /* Accept a connection. */
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    /* Read the request from the browser. */
    memset(buffer, 0, BUFSIZE);
    n = read(newsockfd, buffer, BUFSIZE - 1);
    if (n < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    /* Parse the request. */
    char *method = strtok(buffer, " ");
    char *uri = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    /* Check if the request is valid. */
    if (strcmp(method, "GET") != 0) {
        fprintf(stderr, "ERROR: Invalid request method: %s\n", method);
        exit(1);
    }

    if (strcmp(http_version, "HTTP/1.1") != 0) {
        fprintf(stderr, "ERROR: Invalid HTTP version: %s\n", http_version);
        exit(1);
    }

    /* Send a response to the browser. */
    char *response = "HTTP/1.1 200 OK\r\n\r\nHello, world!";
    n = write(newsockfd, response, strlen(response));
    if (n < 0) {
        perror("ERROR writing to socket");
        exit(1);
    }

    /* Close the connection. */
    close(newsockfd);

    /* Close the socket. */
    close(sockfd);

    return 0;
}