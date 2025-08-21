//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFSIZE 1024

void internetSpeedTest(const char *host, int port) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char recvbuf[BUFSIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(host);
    serv_addr.sin_port = htons(port);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        exit(1);
    }

    send(sockfd, "GET / HTTP/1.1\r\nHost: ", 26, 0);
    send(sockfd, "\r\n", 2, 0);

    bzero(recvbuf, BUFSIZE);
    n = recv(sockfd, recvbuf, BUFSIZE, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }

    printf("Received %d bytes\n", n);
    printf("Content-Length: %d\n", n);
    printf("Content-Type: text/html\n");
    printf("\n");
    printf("%s", recvbuf);
    printf("\n");
}

int main() {
    internetSpeedTest("www.example.com", 80);
    return 0;
}