//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int numbytes;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(SERVER_PORT);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        bzero(buffer, BUF_SIZE);
        numbytes = recv(sockfd, buffer, BUF_SIZE, 0);

        if (numbytes < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        printf("Received data: %s\n", buffer);

        if (strcmp(buffer, "QoS") == 0) {
            newsockfd = socket(AF_INET, SOCK_STREAM, 0);

            if (newsockfd < 0) {
                perror("socket failed");
                exit(EXIT_FAILURE);
            }

            bzero((char *) &cli_addr, sizeof(cli_addr));

            cli_addr.sin_family = AF_INET;
            cli_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
            cli_addr.sin_port = htons(SERVER_PORT);

            if (connect(newsockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr)) < 0) {
                perror("connect failed");
                exit(EXIT_FAILURE);
            }

            send(newsockfd, "QoS", strlen("QoS"), 0);
            close(newsockfd);
        }
    }

    close(sockfd);

    return 0;
}