//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 8080
#define SA struct sockaddr

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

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
        sd = read(newsockfd, buffer, sizeof(buffer));
        if (sd < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }
        buffer[sd] = '\0';
        printf("Received message: %s\n", buffer);

        write(newsockfd, buffer, strlen(buffer));
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}