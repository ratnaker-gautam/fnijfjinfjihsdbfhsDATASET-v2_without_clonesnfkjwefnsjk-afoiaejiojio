//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, portno, clilen, ret, i;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    ret = bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        puts("New connection!");

        ret = send(newsockfd, "Welcome to the server!", 24, 0);
        if (ret == -1) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            ret = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (ret == 0) {
                puts("Client disconnected");
                close(newsockfd);
                break;
            } else if (ret == -1) {
                perror("recv failed");
                exit(EXIT_FAILURE);
            }

            printf("Received message: %s\n", buffer);

            ret = send(newsockfd, buffer, strlen(buffer), 0);
            if (ret == -1) {
                perror("send failed");
                exit(EXIT_FAILURE);
            }
        }
    }

    close(sockfd);
    return 0;
}