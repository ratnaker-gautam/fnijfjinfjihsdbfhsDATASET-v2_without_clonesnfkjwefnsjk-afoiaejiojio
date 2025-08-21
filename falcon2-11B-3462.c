//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: retro
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("ERROR opening socket\n");
        exit(1);
    }

    portno = 12345; // choose a port number
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("ERROR on binding\n");
        exit(1);
    }

    listen(sockfd, 5); // queue up to 5 pending connections

    while (1) {
        socklen_t clilen = sizeof(struct sockaddr_in);
        int newsockfd = accept(sockfd, (struct sockaddr *) &serv_addr, &clilen);
        if (newsockfd < 0) {
            printf("ERROR on accept\n");
            exit(1);
        }

        char buffer[256];
        bzero(buffer, 256);
        n = read(newsockfd, buffer, 255);
        if (n < 0) {
            printf("ERROR reading from socket\n");
            exit(1);
        }

        printf("Client said: %s\n", buffer);
        bzero(buffer, 256);
        n = write(newsockfd, buffer, 255);
        if (n < 0) {
            printf("ERROR writing to socket\n");
            exit(1);
        }

        close(newsockfd);
    }

    close(sockfd);
    exit(0);
}