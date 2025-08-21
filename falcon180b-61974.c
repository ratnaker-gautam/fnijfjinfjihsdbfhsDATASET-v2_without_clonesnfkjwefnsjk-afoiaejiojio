//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUF_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error_handling("Error opening socket");
    }

    bzero(&serv_addr, sizeof(serv_addr));
    portno = atoi("8080");
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("Error binding socket");
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            error_handling("Error accepting connection");
        }

        send(newsockfd, "Welcome to the server!\r\n", strlen("Welcome to the server!\r\n"), 0);

        while (1) {
            bzero(buffer, BUF_SIZE);
            n = recv(newsockfd, buffer, BUF_SIZE, 0);
            if (n == 0) {
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}