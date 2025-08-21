//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define BUFLEN 128

int main() {
    struct sockaddr_in addr;
    int sockfd;
    int count = 0;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(80);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFLEN];
    while (1) {
        count++;
        memset(buffer, 0, BUFLEN);
        sprintf(buffer, "GET / HTTP/1.0\r\n\r\n");
        if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        char response[BUFLEN];
        memset(response, 0, BUFLEN);
        recv(sockfd, response, BUFLEN - 1, 0);
        printf("Received response: %s\n", response);
    }

    close(sockfd);
    return 0;
}