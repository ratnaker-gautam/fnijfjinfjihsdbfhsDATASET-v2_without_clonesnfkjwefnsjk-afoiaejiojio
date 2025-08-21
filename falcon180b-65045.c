//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX 1024

int main() {
    int sockfd, newsockfd, addrlen, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        puts("Waiting for connection...");

        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        puts("Connection established");

        while (1) {
            bzero(buffer, MAX);

            fgets(buffer, MAX, stdin);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            send(newsockfd, buffer, strlen(buffer), 0);

            if (strcmp(buffer, "exit") == 0) {
                break;
            }

            bzero(buffer, MAX);

            recv(newsockfd, buffer, MAX, 0);

            printf("Client message: %s\n", buffer);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}