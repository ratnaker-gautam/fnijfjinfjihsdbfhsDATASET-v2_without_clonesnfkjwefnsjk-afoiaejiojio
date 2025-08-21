//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define HTTP_PORT 80
#define HTTP_HEADER "GET / HTTP/1.1\nHost: www.example.com\n\n"

int main(void) {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char recvbuf[4096];

    /* Create a socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    /* Connect to the server */
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(HTTP_PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    /* Send the HTTP request */
    n = write(sockfd, HTTP_HEADER, strlen(HTTP_HEADER));
    if (n < 0) {
        perror("write");
        exit(1);
    }

    /* Receive the HTTP response */
    memset(recvbuf, 0, sizeof(recvbuf));
    n = read(sockfd, recvbuf, sizeof(recvbuf));
    if (n < 0) {
        perror("read");
        exit(1);
    }

    /* Print the HTTP response */
    printf("%s", recvbuf);

    /* Close the socket */
    close(sockfd);

    return 0;
}