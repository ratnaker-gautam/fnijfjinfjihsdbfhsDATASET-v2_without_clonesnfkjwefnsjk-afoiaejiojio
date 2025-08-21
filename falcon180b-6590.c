//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024
#define SERVER_PORT 8080

int main(int argc, char **argv) {
    int sockfd, newsockfd, portno, clilen, ret;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = SERVER_PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    ret = bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd == -1) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        bzero(buffer, BUF_SIZE);
        ret = read(newsockfd, buffer, BUF_SIZE);
        if (ret == 0) {
            printf("Client disconnected\n");
            break;
        }
        printf("Received message: %s\n", buffer);

        if (strcmp(buffer, "quit") == 0) {
            break;
        }

        ret = write(newsockfd, buffer, strlen(buffer));
        if (ret == -1) {
            perror("write failed");
            exit(EXIT_FAILURE);
        }
    }

    close(newsockfd);
    close(sockfd);

    return 0;
}