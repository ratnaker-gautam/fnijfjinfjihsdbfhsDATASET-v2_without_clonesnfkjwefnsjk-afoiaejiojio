//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <signal.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define TRUE 1
#define FALSE 0
#define MAX 100
#define PORT "5000"
#define SA struct sockaddr

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char *ip;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(PORT));

    if (bind(sockfd, (SA *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);

    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (TRUE) {
        newsockfd = accept(sockfd, (SA *) &cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        puts("New connection");

        sd = socket(AF_INET, SOCK_STREAM, 0);

        if (sd < 0) {
            perror("socket");
            exit(EXIT_FAILURE);
        }

        if (connect(sd, (SA *) &cli_addr, sizeof(cli_addr)) < 0) {
            perror("connect");
            exit(EXIT_FAILURE);
        }

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));
            valread = read(newsockfd, buffer, MAX);

            if (valread <= 0) {
                break;
            }

            write(sd, buffer, strlen(buffer));
        }

        close(newsockfd);
        close(sd);
    }

    return 0;
}