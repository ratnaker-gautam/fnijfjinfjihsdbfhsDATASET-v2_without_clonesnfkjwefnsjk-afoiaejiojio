//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define TRUE 1
#define FALSE 0
#define BACKLOG 10
#define MAXDATASIZE 1024
#define SERVERPORT 8080
#define SERVERIP "127.0.0.1"

typedef struct {
    int sockfd;
    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;
    char buffer[MAXDATASIZE];
} server;

int main() {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    char buffer[MAXDATASIZE];
    server serv;

    printf("Starting Server...\n");

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("socket failed\n");
        exit(0);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&valread, sizeof(valread))) {
        printf("setsockopt failed\n");
        exit(0);
    }

    serv.sockfd = sockfd;
    serv.servaddr.sin_family = AF_INET;
    serv.servaddr.sin_addr.s_addr = inet_addr(SERVERIP);
    serv.servaddr.sin_port = htons(SERVERPORT);

    if (bind(sockfd, (struct sockaddr *)&serv.servaddr, sizeof(serv.servaddr)) < 0) {
        printf("bind failed\n");
        exit(0);
    }

    if (listen(sockfd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(0);
    }

    while (TRUE) {
        clilen = sizeof(serv.cliaddr);
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&serv.cliaddr, (socklen_t*)&clilen)) < 0) {
            printf("accept failed\n");
            exit(0);
        }

        printf("New Connection...\n");
        fflush(stdout);

        for (i = 0; i < BACKLOG; i++) {
            if (serv.sockfd > newsockfd) {
                close(serv.sockfd);
                serv.sockfd = newsockfd;
            }
        }

        while ((valread = read(newsockfd, buffer, MAXDATASIZE)) > 0) {
            if (send(serv.sockfd, buffer, valread, 0) < 0) {
                printf("send failed\n");
                exit(0);
            }
        }

        if (valread == 0) {
            printf("Client Disconnected...\n");
            fflush(stdout);
            close(newsockfd);
        }
    }

    close(sockfd);
    return 0;
}