//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {

    int sockfd, newsockfd, portno, clilen, n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        printf("Error creating socket! ");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi("8080"));

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket! ");
        exit(1);
    }

    listen(sockfd, 5);

    printf("Server is listening on port 8080! ");

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (newsockfd < 0) {
            printf("Error accepting connection! ");
            exit(1);
        }

        printf("Connection established with client! ");

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            n = read(newsockfd, buffer, BUFFER_SIZE);

            if (n < 0) {
                printf("Error reading from client! ");
                exit(1);
            }

            if (n == 0) {
                printf("Client disconnected! ");
                break;
            }

            printf("Received message from client: %s", buffer);

            send(newsockfd, buffer, strlen(buffer), 0);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}