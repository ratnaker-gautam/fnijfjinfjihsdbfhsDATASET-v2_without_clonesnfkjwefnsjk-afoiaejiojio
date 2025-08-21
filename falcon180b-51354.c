//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFF_SIZE 1024

void error_handling(char* message) {
    perror(message);
    exit(1);
}

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUFF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0)
        error_handling("Error opening socket");

    portno = 8080;

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("Error binding socket");

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
    if (newsockfd < 0)
        error_handling("Error accepting connection");

    bzero(buffer, BUFF_SIZE);

    while (1) {
        bzero(buffer, BUFF_SIZE);
        fgets(buffer, BUFF_SIZE, stdin);
        send(newsockfd, buffer, strlen(buffer), 0);

        memset(buffer, 0, BUFF_SIZE);
        recv(newsockfd, buffer, BUFF_SIZE, 0);
        printf("Received message: %s\n", buffer);
    }

    close(sockfd);
    close(newsockfd);
    return 0;
}