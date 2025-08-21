//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i, val;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    portno = 8080;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    send(newsockfd, "Welcome to the server\r\n", 23, 0);

    while (1) {
        bzero(buffer, 1024);
        recv(newsockfd, buffer, 1024, 0);
        buffer[strcspn(buffer, "\r\n")] = '\0';
        printf("Received message: %s\n", buffer);

        if (strncmp(buffer, "bye", 3) == 0) {
            send(newsockfd, "Goodbye\r\n", 9, 0);
            close(newsockfd);
            break;
        }
    }

    close(sockfd);
    return 0;
}