//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int addrlen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0)
        error_handling("socket failed");

    bzero(&serv_addr, sizeof(serv_addr));

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    listen(sockfd, 5);

    addrlen = sizeof(cli_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

    if (newsockfd < 0)
        error_handling("accept failed");

    printf("Connection with client established\n");

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        if (recv(newsockfd, buffer, BUFFER_SIZE, 0) < 0)
            error_handling("recv failed");

        printf("Received message: %s\n", buffer);

        if (strcmp(buffer, "bye") == 0) {
            printf("Closing connection with client\n");
            close(newsockfd);
            exit(0);
        }
    }

    return 0;
}