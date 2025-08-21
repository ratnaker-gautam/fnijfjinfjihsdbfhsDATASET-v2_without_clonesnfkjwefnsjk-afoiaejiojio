//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(0);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding to port\n");
        exit(0);
    }

    listen(sockfd, 5);
    addrlen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

    if (newsockfd < 0) {
        printf("Error accepting connection\n");
        exit(0);
    }

    while (1) {
        bzero(buffer, MAX);
        n = read(newsockfd, buffer, MAX);
        if (n < 0) {
            printf("Error reading data\n");
            exit(0);
        }

        printf("Received data: %s\n", buffer);
        send(newsockfd, buffer, strlen(buffer), 0);
    }

    close(sockfd);
    close(newsockfd);
    return 0;
}