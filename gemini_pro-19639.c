//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 80

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in servaddr;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        return 1;
    }

    char *request = "GET / HTTP/1.1\r\nHost: "
                    "example.com\r\n\r\n";

    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("send");
        return 1;
    }

    char response[4096];
    while ((n = recv(sockfd, response, sizeof(response), 0)) > 0) {
        fwrite(response, 1, n, stdout);
    }

    if (n < 0) {
        perror("recv");
        return 1;
    }

    close(sockfd);

    return 0;
}