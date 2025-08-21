//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

void handleRequest(int sockfd) {
    char buffer[1024];
    int n;

    n = read(sockfd, buffer, sizeof(buffer));
    if (n == 0) {
        return;
    }

    printf("Request: %s\n", buffer);

    if (strcmp(buffer, "GET /index.html HTTP/1.1\r\nHost: localhost\r\n\r\n") == 0) {
        char* response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Welcome to my website!</h1></body></html>";
        write(sockfd, response, strlen(response));
        return;
    }

    char* response = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Page not found</h1></body></html>";
    write(sockfd, response, strlen(response));
}

int main(int argc, char *argv[]) {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        portno = PORT;
        socklen_t clilen = sizeof(serv_addr);

        int newsockfd = accept(sockfd, (struct sockaddr *) &serv_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        handleRequest(newsockfd);
    }

    close(sockfd);
    return 0;
}