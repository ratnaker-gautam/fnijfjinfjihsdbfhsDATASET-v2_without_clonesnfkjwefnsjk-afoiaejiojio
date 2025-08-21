//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <math.h>

#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int num;
    double result;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

    if (newsockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    send(newsockfd, "Welcome to the Math Server\n", strlen("Welcome to the Math Server\n"), 0);

    while (1) {
        bzero(buffer, MAX);
        recv(newsockfd, buffer, MAX, 0);

        if (strcmp(buffer, "exit") == 0) {
            send(newsockfd, "Goodbye!\n", strlen("Goodbye!\n"), 0);
            close(newsockfd);
            exit(EXIT_SUCCESS);
        }

        num = atoi(buffer);
        result = sqrt(num);

        sprintf(buffer, "The square root of %d is %.2lf\n", num, result);
        send(newsockfd, buffer, strlen(buffer), 0);
    }

    close(sockfd);
    return 0;
}