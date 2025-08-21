//Falcon-180B DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX 100

int main() {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (newsockfd < 0) {
            printf("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection Established with %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        sd = dup(newsockfd);

        if (sd < 0) {
            printf("dup failed");
            exit(EXIT_FAILURE);
        }

        close(newsockfd);

        while (1) {
            bzero(buffer, MAX);
            valread = read(sd, buffer, MAX);

            if (valread <= 0) {
                printf("Connection closed by client\n");
                break;
            }

            printf("Received message: %s", buffer);

            send(sd, buffer, strlen(buffer), 0);
        }

        close(sd);
    }

    close(sockfd);

    return 0;
}