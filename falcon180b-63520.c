//Falcon-180B DATASET v1.0 Category: Networking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX 100
#define PORT 8080
#define SA struct sockaddr

int main() {
    int sockfd, newsockfd, clilen, sd;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);

    if (newsockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        bzero(buffer, sizeof(buffer));
        sd = read(newsockfd, buffer, MAX);
        if (sd < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }
        buffer[sd] = '\0';
        printf("Received string: %s\n", buffer);
        send(newsockfd, buffer, strlen(buffer), 0);
    }
    close(newsockfd);
    close(sockfd);
    return 0;
}