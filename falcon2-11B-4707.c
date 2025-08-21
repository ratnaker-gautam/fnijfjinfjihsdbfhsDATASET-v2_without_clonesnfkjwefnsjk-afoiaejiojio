//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sockfd, portno, newsockfd, pid;
    struct sockaddr_in serv_addr, cli_addr;
    int clilen = sizeof(cli_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(12345);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    portno = htons(12345);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        pid = fork();
        if (pid < 0) {
            perror("ERROR on fork");
            exit(1);
        } else if (pid == 0) {
            // Child process handling FTP commands
            close(sockfd);
            close(newsockfd);
            char buffer[256];
            bzero(buffer, 256);
            while (1) {
                bzero(buffer, 256);
                read(newsockfd, buffer, 255);
                if (strncmp(buffer, "QUIT", 4) == 0) {
                    break;
                }
                printf("Client: %s\n", buffer);
                bzero(buffer, 256);
                write(newsockfd, buffer, 256);
            }
            close(newsockfd);
            exit(0);
        } else {
            // Parent process handling new connections
            close(newsockfd);
        }
    }

    return 0;
}