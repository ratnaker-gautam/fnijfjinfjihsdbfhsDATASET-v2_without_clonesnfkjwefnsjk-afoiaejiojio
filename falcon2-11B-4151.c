//Falcon2-11B DATASET v1.0 Category: Building a HTTP Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buf[BUF_SIZE];
    char url[] = "http://www.google.com/";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    if (send(sockfd, url, strlen(url), 0) < 0) {
        perror("ERROR sending request");
        exit(EXIT_FAILURE);
    }

    bzero(buf, BUF_SIZE);
    n = recv(sockfd, buf, BUF_SIZE, 0);

    if (n < 0) {
        perror("ERROR receiving response");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", buf);

    close(sockfd);

    return 0;
}